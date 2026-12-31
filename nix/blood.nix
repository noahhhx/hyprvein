{
  lib,
  stdenv,
  fetchurl,
  autoPatchelfHook,
  makeWrapper,
  clang,
}:

# Upstream's prebuilt release. To update, change `version` and take the new hash from
# `nix store prefetch-file <url>`; it should match the release's SHA256SUMS.txt.
stdenv.mkDerivation (finalAttrs: {
  pname = "blood";
  version = "0.0.28";

  src = fetchurl {
    url = "https://github.com/anomalyco/blood/releases/download/v${finalAttrs.version}/blood-${finalAttrs.version}-linux-x86_64.tar.gz";
    hash = "sha256-ZyL0jsBAcBdZXAU5aCB3EyOFYHcQ8WV+N2aISmSDNls=";
  };
  sourceRoot = ".";

  nativeBuildInputs = [
    autoPatchelfHook
    makeWrapper
  ];

  dontConfigure = true;
  dontBuild = true;
  dontStrip = true;

  # blood finds std-store and share next to its own binary, so keep the release together.
  # BLOOD_TOOLCHAIN_AUTO=0: downloaded toolchains don't run on NixOS, so don't fetch them.
  installPhase = ''
    runHook preInstall
    mkdir -p $out/libexec/blood $out/bin
    cp -r blood blood-dev std-store share LICENSE THIRD-PARTY-NOTICES.md UNICODE-LICENSE.txt $out/libexec/blood/
    for exe in blood blood-dev; do
      makeWrapper $out/libexec/blood/$exe $out/bin/$exe \
        --set-default BLOOD_CC ${clang}/bin/clang \
        --set-default BLOOD_TOOLCHAIN_AUTO 0
    done
    runHook postInstall
  '';

  meta = {
    description = "Compiler and tools for the Blood programming language";
    homepage = "https://github.com/anomalyco/blood";
    license = lib.licenses.mit;
    sourceProvenance = [ lib.sourceTypes.binaryNativeCode ];
    platforms = [ "x86_64-linux" ];
    mainProgram = "blood";
  };
})
