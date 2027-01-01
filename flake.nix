{
  description = "hyprvein: share one mouse and keyboard between Hyprland machines";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs =
    { self, nixpkgs }:
    let
      system = "x86_64-linux";
      pkgs = nixpkgs.legacyPackages.${system};
      hyprvein = pkgs.callPackage ./nix/package.nix { };
      docs = pkgs.callPackage ./nix/docs.nix { };
    in
    {
      packages.${system} = {
        default = hyprvein;
        hyprvein = hyprvein;
      };
      checks.${system}.default = hyprvein;
      devShells.${system}.docs = pkgs.mkShell { packages = [ docs ]; };
    };
}
