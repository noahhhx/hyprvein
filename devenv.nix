{ pkgs, ... }:
let
  blood = pkgs.callPackage ./nix/blood.nix { };
  docs = pkgs.callPackage ./nix/docs.nix { };
in
{
  packages = [
    blood
    docs
    pkgs.libxkbcommon
  ];

  files = {
    # Blood's own agent skill, from the same release as the compiler.
    ".agents/skills/blood".source = "${blood}/libexec/blood/share/skill";
  };

  enterTest = ''
    blood --version
    test -f .agents/skills/blood/SKILL.md
  '';
}
