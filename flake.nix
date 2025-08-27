{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/25.11-pre";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = import nixpkgs { inherit system; };
      in
      with pkgs;
      {
        devShells = {
          default = mkShell {
            buildInputs = [
                gnumake
                gcc_multi
                cmake
                qt6.full
                qt6.qtwebengine
            ];
          };
        };
      }
    );
}
