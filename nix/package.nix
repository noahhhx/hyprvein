{
  lib,
  stdenv,
  callPackage,
  cacert,
  git,
  stdenvNoCC,
  libxkbcommon,
  pkg-config,
}:

let
  blood = callPackage ./blood.nix { };
  version = builtins.head (
    builtins.match ''.*[[:space:]]version:[[:space:]]*"([^"]+)".*'' (builtins.readFile ../package.blood)
  );
  # The packages in package.lock, which the build sandbox has no network to fetch.
  # When the lock or the Blood version changes, set `outputHash` to lib.fakeHash and take the new one from the failed build.
  packages = stdenvNoCC.mkDerivation {
    name = "hyprvein-blood-packages";
    src = lib.fileset.toSource {
      root = ../.;
      fileset = lib.fileset.unions [
        ../package.blood
        ../package.lock
      ];
    };
    nativeBuildInputs = [
      blood
      cacert
      git
    ];
    buildPhase = ''
      export HOME=$TMPDIR BLOOD_PKG_CACHE=$out
      mkdir -p $out
      blood pkg fetch
      rm -rf $out/git
    '';
    dontInstall = true;
    dontFixup = true;
    outputHashMode = "recursive";
    outputHash = "sha256-GYtbmpxWi/dGO24JJLUDG1mi8i7lWx9adblRLsPpaEI=";
  };
in
stdenv.mkDerivation {
  pname = "hyprvein";
  inherit version;

  src = lib.fileset.toSource {
    root = ../.;
    fileset = lib.fileset.unions [
      ../package.blood
      ../package.lock
      ../src
      ../examples
      ../LICENSE
      ../packaging/hyprvein.service
      ../packaging/hyprvein.desktop
      ../docs/assets/logo.svg
    ];
  };

  nativeBuildInputs = [
    blood
    pkg-config
  ];
  buildInputs = [ libxkbcommon ];

  # Blood keeps caches under HOME. Generic CPU: Blood defaults to x86-64-v3.
  # Each command runs on its own line, so a failure stops the build.
  buildPhase = ''
    runHook preBuild
    export HOME=$TMPDIR BLOOD_CPU=generic BLOOD_PKG_CACHE=$TMPDIR/packages
    cp -r ${packages} $BLOOD_PKG_CACHE
    chmod -R u+w $BLOOD_PKG_CACHE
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
    install -Dm644 examples/config.toml $out/share/doc/hyprvein/examples/config.toml
    # NixOS puts share/systemd/user of systemPackages in the user unit path.
    install -Dm644 packaging/hyprvein.service $out/share/systemd/user/hyprvein.service
    substituteInPlace $out/share/systemd/user/hyprvein.service \
      --replace-fail "ExecStart=hyprvein service" "ExecStart=$out/bin/hyprvein service"
    mkdir -p $out/share/systemd/user/graphical-session.target.wants
    ln -s ../hyprvein.service $out/share/systemd/user/graphical-session.target.wants/hyprvein.service
    install -Dm644 packaging/hyprvein.desktop $out/share/applications/hyprvein.desktop
    substituteInPlace $out/share/applications/hyprvein.desktop \
      --replace-fail "Exec=hyprvein gui" "Exec=$out/bin/hyprvein gui"
    install -Dm644 docs/assets/logo.svg $out/share/icons/hicolor/scalable/apps/hyprvein.svg
    install -Dm644 src/gui/font-license.txt $out/share/doc/hyprvein/font-license.txt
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
