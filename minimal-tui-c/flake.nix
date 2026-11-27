{
  description = "Minimal TUI File Manager in Pure C";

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
        packages.default = pkgs.stdenv.mkDerivation {
          pname = "minimal-tui";
          version = "0.1.0";

          src = self;

          buildInputs = with pkgs; [
            ncurses
            pkg-config
          ];

          nativeBuildInputs = with pkgs; [
            gcc
            gnumake
            pkg-config
          ];

          buildPhase = ''
            make
          '';

          installPhase = ''
            mkdir -p $out/bin
            cp bin/minimal-tui $out/bin/
          '';

          meta = with pkgs.lib; {
            description = "Minimal TUI file manager in pure C";
            license = licenses.mit;
            maintainers = [ ];
            platforms = platforms.linux;
          };
        };

        devShells.default = pkgs.mkShell {
          buildInputs = with pkgs; [
            gcc
            gnumake
            ncurses
            pkg-config
            gdb
            valgrind
            clang-tools
          ];

          shellHook = ''
            export LD_LIBRARY_PATH="${pkgs.ncurses}/lib:$LD_LIBRARY_PATH"
            echo "🖥️  Minimal TUI Development Environment"
            echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
            echo "Commands:"
            echo "  make          - Build the TUI"
            echo "  make run      - Build and run"
            echo "  make clean    - Clean build artifacts"
            echo "  gdb ./bin/minimal-tui - Debug"
            echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
          '';
        };

        apps.default = {
          type = "app";
          program = "${self.packages.${system}.default}/bin/minimal-tui";
        };
      }
    );
}

