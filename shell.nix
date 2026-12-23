{ pkgs ? import <nixpkgs> {} }:

let
  picoSdkVersion = "2.1.1";
  picoSdk = pkgs.fetchFromGitHub {
    owner = "raspberrypi";
    repo = "pico-sdk";
    rev = picoSdkVersion;
    fetchSubmodules = true;
    hash = "sha256-8ru1uGjs11S2yQ+aRAvzU53K8mreZ+CC3H+ijfctuqg=";
  };
in
pkgs.mkShell {
  name = "pico-wokwi-env";
  nativeBuildInputs = with pkgs; [
    gcc gdb
    cmake
    ninja
    python3
    gcc-arm-embedded
    clang-tools
    pkg-config
  ];
  shellHook = ''
    export PICO_SDK_PATH="${picoSdk}"
    if [ ! -f "./pico_sdk_import.cmake" ] && [ -f "$PICO_SDK_PATH/external/pico_sdk_import.cmake" ]; then
      cp "$PICO_SDK_PATH/external/pico_sdk_import.cmake" ./pico_sdk_import.cmake
    fi
    echo "PICO_SDK_PATH=$PICO_SDK_PATH"
  '';
}