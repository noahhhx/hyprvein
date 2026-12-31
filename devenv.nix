{ pkgs, ... }:
let
  blood = pkgs.callPackage ./nix/blood.nix { };
in
{
  packages = [
    blood
    pkgs.libei
    pkgs.libxkbcommon
    pkgs.wayland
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
