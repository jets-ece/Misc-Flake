{
  description = "C ncurses program compiled as AppImages for x86_64 and arm64";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = nixpkgs.legacyPackages.${system};

        buildProgram = pkgs.stdenv.mkDerivation {
          pname = "ncurses-app";
          version = "1.0.0";
          
          src = ./src;
          
          buildInputs = with pkgs; [
            ncurses
            pkg-config
          ];
          
          buildPhase = ''
            gcc -o ncurses-app main.c $(pkg-config --cflags --libs ncurses)
          '';
          
          installPhase = ''
            mkdir -p $out/bin
            cp ncurses-app $out/bin/
          '';
        };

        mkAppImage = program:
          pkgs.stdenv.mkDerivation {
            pname = "ncurses-app-appimage";
            version = "1.0.0";
            
            dontUnpack = true;
            
            buildInputs = with pkgs; [
              ncurses
              coreutils
            ];
            
            buildPhase = ''
              # Create AppDir structure
              mkdir -p AppDir/usr/bin
              mkdir -p AppDir/usr/lib
              mkdir -p AppDir/usr/share/applications
              
              # Copy binary
              cp ${program}/bin/ncurses-app AppDir/usr/bin/
              chmod +x AppDir/usr/bin/ncurses-app
              
              # Copy ncurses libraries
              cp -L ${pkgs.ncurses}/lib/libncurses.so* AppDir/usr/lib/ 2>/dev/null || true
              cp -L ${pkgs.ncurses}/lib/libncursesw.so* AppDir/usr/lib/ 2>/dev/null || true
              
              # Create AppRun script
              cat > AppDir/AppRun << 'EOF'
              #!/bin/sh
              HERE="$(cd "$(dirname "$0")" && pwd)"
              export LD_LIBRARY_PATH="$HERE/usr/lib:$LD_LIBRARY_PATH"
              exec "$HERE/usr/bin/ncurses-app" "$@"
              EOF
              chmod +x AppDir/AppRun
              
              # Create desktop entry
              mkdir -p AppDir/usr/share/applications
              cat > AppDir/usr/share/applications/ncurses-app.desktop << 'EOF'
              [Desktop Entry]
              Type=Application
              Name=NCurses App
              Exec=ncurses-app
              Icon=application-x-executable
              Categories=Utilities;
              EOF
            '';
            
            installPhase = ''
              mkdir -p $out
              
              # Step 1: Create the wrapper script (without tar yet)
              WRAPPER="$out/ncurses-app.AppImage"
              cat > "$WRAPPER" << 'SCRIPT_EOF'
              #!/bin/sh
              # Self-extracting AppImage
              APPIMAGE="$0"
              TMPDIR=$(mktemp -d)
              cleanup() { rm -rf "$TMPDIR"; }
              trap cleanup EXIT
              
              # Extract tar.gz from this script (skip first N bytes)
              SCRIPT_SIZE=$(sed -n '/^__ARCHIVE_BELOW__/=' "$APPIMAGE")
              SCRIPT_SIZE=$((''${SCRIPT_SIZE:-0} * 1))
              
              if [ -z "$SCRIPT_SIZE" ] || [ "$SCRIPT_SIZE" -eq 0 ]; then
                echo "Error: Could not find archive" >&2
                exit 1
              fi
              
              tail -n +$((SCRIPT_SIZE + 1)) "$APPIMAGE" | tar xz -C "$TMPDIR" || {
                echo "Error: Failed to extract archive" >&2
                exit 1
              }
              
              export LD_LIBRARY_PATH="$TMPDIR/usr/lib:$LD_LIBRARY_PATH"
              exec "$TMPDIR/usr/bin/ncurses-app" "$@"
              exit 1
              __ARCHIVE_BELOW__
              SCRIPT_EOF
              
              chmod +x "$WRAPPER"
              
              # Step 2: Append the tar.gz
              cd AppDir
              tar cz . >> "$WRAPPER"
            '';
          };

      in
      {
        packages = {
          default = mkAppImage buildProgram;
          appimage = mkAppImage buildProgram;
          program = buildProgram;
        };

        devShells.default = pkgs.mkShell {
          buildInputs = with pkgs; [
            gcc
            ncurses
            pkg-config
          ];
        };
      }
    );
}

