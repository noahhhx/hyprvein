{
  lib,
  stdenv,
  callPackage,
  libei,
  libxkbcommon,
  wayland,
  pkg-config,
}:

let
  blood = callPackage ./blood.nix { };
  # The one version source is the `version` field in package.blood.
  version = builtins.head (
    builtins.match ''.*[[:space:]]version:[[:space:]]*"([^"]+)".*'' (builtins.readFile ../package.blood)
  );
in
stdenv.mkDerivation {
  pname = "hyprvein";
  inherit version;

  src = lib.fileset.toSource {
    root = ../.;
    fileset = lib.fileset.unions [
      ../package.blood
      ../src
      ../csrc
      ../LICENSE
    ];
  };

  nativeBuildInputs = [
    blood
    pkg-config
  ];
  buildInputs = [
    libei
    libxkbcommon
    wayland
  ];

  # Blood keeps caches under HOME. Generic CPU: Blood defaults to x86-64-v3.
  # Each command runs on its own line, so a failure stops the build.
  buildPhase = ''
    runHook preBuild
    export HOME=$TMPDIR BLOOD_CPU=generic
    blood build -o hyprvein
    runHook postBuild
  '';

  doCheck = true;
  checkPhase = ''
    runHook preCheck
    blood check
    blood lint
    blood test
    runHook postCheck
  '';

  installPhase = ''
    runHook preInstall
    install -Dm755 hyprvein $out/bin/hyprvein
    install -Dm644 LICENSE $out/share/doc/hyprvein/copyright
    runHook postInstall
  '';

  meta = {
    description = "Share one mouse and keyboard between Hyprland machines";
    homepage = "https://github.com/noahhhx/hyprvein";
    license = lib.licenses.mit;
    platforms = [ "x86_64-linux" ];
    mainProgram = "hyprvein";
  };
}
