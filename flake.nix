{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs";
    flake-utils.url = "github:numtide/flake-utils";
  };
  outputs = { self, nixpkgs, flake-utils }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = nixpkgs.legacyPackages.${system};
        llvm = pkgs.llvmPackages;
        lib = nixpkgs.lib;
      in
      {
        devShell = pkgs.mkShell {
          buildInputs = with pkgs; [
            pkg-config
            llvm.clang
            llvm.libcxx
            llvm.clang-tools
            ntl
          ];

          # This shellHook is crucial for making clangd work with direnv
          shellHook = ''
            # Set up C and C++ paths for clangd
            export CPATH="${lib.makeSearchPathOutput "dev" "include" [
              llvm.libcxx
              llvm.clang
            ]}:$CPATH"
            # Ensure clangd can find standard libraries
            export CPLUS_INCLUDE_PATH="${lib.makeSearchPathOutput "dev" "include" [
              llvm.libcxx
            ]}:$CPLUS_INCLUDE_PATH"
            # Make sure we're using the right clangd
            export PATH="${lib.makeBinPath [ llvm.clang-tools ]}:$PATH"
            echo "C++ development environment initialized with LLVM toolchain"
          '';
        };
      });
}
