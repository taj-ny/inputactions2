{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    andromeda = {
      url = "git+https://codeberg.org/taj_ny/andromeda";
      inputs.nixpkgs.follows = "nixpkgs";
    };
  };

  outputs = { andromeda, nixpkgs, ... }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };
    in
    {
      packages.${system} = rec {
        default = pkgs.kdePackages.callPackage ./nix/package.nix { andromeda = andromeda.packages.${system}.default; };
        inputactions = default;
      };
    };
}
