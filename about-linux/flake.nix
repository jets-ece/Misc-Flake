{
  description = "About This Computer - GTK Linux Application";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = nixpkgs.legacyPackages.${system};
      in
      {
        packages = {
          default = pkgs.stdenv.mkDerivation {
            pname = "about-linux";
            version = "1.0.0";

            src = self;

            buildInputs = with pkgs; [
              gtk3
              gdk-pixbuf
              pkg-config
              gcc
              gnumake
            ];

            nativeBuildInputs = with pkgs; [
              pkg-config
            ];

            buildPhase = ''
              make
            '';

            installPhase = ''
              mkdir -p $out/bin
              cp about-linux $out/bin/
              
              # Optional: Install desktop entry
              mkdir -p $out/share/applications
              cat > $out/share/applications/about-linux.desktop << EOF
              [Desktop Entry]
              Type=Application
              Name=About This Computer
              Exec=$out/bin/about-linux
              Icon=system-information
              Categories=System;
              Terminal=false
              EOF
            '';

            meta = with pkgs.lib; {
              description = "About This Computer - System information display for Linux";
              homepage = "https://github.com/yourusername/about-linux";
              license = licenses.mit;
              maintainers = [ ];
              platforms = platforms.linux;
            };
          };

          # Minimal version without fastfetch dependency
          minimal = pkgs.stdenv.mkDerivation {
            pname = "about-linux-minimal";
            version = "1.0.0";
            src = self;

            buildInputs = with pkgs; [
              gtk3
              gdk-pixbuf
              pkg-config
            ];

            nativeBuildInputs = with pkgs; [
              pkg-config
              gcc
              gnumake
            ];

            buildPhase = "make";
            installPhase = ''
              mkdir -p $out/bin
              cp about-linux $out/bin/
            '';
          };
        };

        devShells.default = pkgs.mkShell {
          buildInputs = with pkgs; [
            gtk3
            gdk-pixbuf
            pkg-config
            gcc
            gnumake
            fastfetch
            gdb
            valgrind
            clang-tools
            bear
          ];

          shellHook = ''
            export CC=gcc
            export PKG_CONFIG_PATH="${pkgs.gtk3}/lib/pkgconfig:${pkgs.gdk-pixbuf}/lib/pkgconfig"
            echo "🖥️  About Linux Development Environment"
            echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
            echo "Commands:"
            echo "  make          Build the application"
            echo "  make clean    Clean build artifacts"
            echo "  ./about-linux Run the application"
            echo "  fastfetch     Display system information"
            echo "  gdb ./about-linux  Debug with GDB"
            echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
          '';
        };

        apps = {
          default = {
            type = "app";
            program = "${self.packages.${system}.default}/bin/about-linux";
          };

          minimal = {
            type = "app";
            program = "${self.packages.${system}.minimal}/bin/about-linux";
          };
        };

        formatter.${system} = pkgs.nixpkgs-fmt;
      }
    );
}

