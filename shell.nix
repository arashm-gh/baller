{ pkgs ? import <nixpkgs> {} }:
  pkgs.mkShell {
    nativeBuildInputs = with pkgs.buildPackages; [
      pkg-config
      clang-tools
      bear
      gnumake
      SDL2
    ];
  }
