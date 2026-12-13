{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";
  };

  outputs = { self, nixpkgs }:
  let
    system = "x86_64-linux";
    pkgs = import nixpkgs { inherit system; };
    lib = nixpkgs.lib;
    tests = true;
  in
  {
    packages.${system} = rec {
      web-server = pkgs.stdenv.mkDerivation {
        pname = "web-server";
        version = "1.0.0";
        src = ./.;

        nativeBuildInputs = with pkgs; [ 
          cmake
          ninja
        ];

        buildInputs = lib.optional tests pkgs.gtest;

        cmakeFlags = lib.optional tests "-DENABLE_TESTS=1";
        makeTarget = "web-server";
        enableParallelBuilding = true;
      };
      default = web-server;
    };

    devShells.${system}.default = pkgs.mkShell {
      inputsFrom = [ self.packages.${system}.web-server ];
      packages = with pkgs; [
        clang-tools
        cloudflared
        apacheHttpd
      ];
    };
  };
}
