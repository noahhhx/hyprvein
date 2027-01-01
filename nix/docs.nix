{
  python3,
  symlinkJoin,
  writeShellScriptBin,
}:

let
  python = python3.withPackages (
    ps: with ps; [
      mkdocs
      mkdocs-material
      mike
    ]
  );
  # nixpkgs' own `mike` script puts a mkdocs without the Material theme first on PATH,
  # and mike runs `mkdocs build` through PATH. Start mike from this environment instead.
  mikeCommand = writeShellScriptBin "mike" ''
    export PATH=${python}/bin:$PATH
    exec ${python}/bin/python -c 'import sys; from mike.driver import main; sys.exit(main())' "$@"
  '';
in
symlinkJoin {
  name = "docs-tools";
  paths = [
    mikeCommand
    python
  ];
}
