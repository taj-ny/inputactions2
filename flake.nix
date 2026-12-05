{
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/55bfb4d7437bd4e09ab7cba58a43bd68eb310044";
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
