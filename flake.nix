# Flake used for development with nix
{
  inputs = {
    nixpkgs.url = "nixpkgs/nixos-25.11";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = inputs:
    inputs.flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = import inputs.nixpkgs { inherit system; };
      in
      {
        devShell = pkgs.mkShell {
          hardeningDisable = [ "all" ];

          packages = with pkgs; [
            # = build tools =
            cmake
            pkg-config

            # = formatting =
            clang-tools

            # = libs =
            mir
            libxkbcommon
            libGL
            glm
            boost
            libgbm

            # = debug =
            gdb
          ];
        };

        packages.default = pkgs.callPackage ./default.nix { };
      });
}
