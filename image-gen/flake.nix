{
  description = "Python 3.13 dev environment with numpy";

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
        devShells.default = pkgs.mkShell {
          buildInputs = with pkgs; [
            python313
            python313Packages.setuptools
            python313Packages.wheel
            python313Packages.numpy
	    python313Packages.pip
            python313Packages.graphviz
            python313Packages.tkinter
            #python313Packages.torch
            #python313Packages.diffusers
            #python313Packages.transformers
            #python313Packages.peft
  	];
  	#shellHook = ''
   	#python -m venv .venv
    	#source .venv/bin/activate
    	#pip install torch transformers safetensors diffusers
  	#'';
	};
      }
    );
}

