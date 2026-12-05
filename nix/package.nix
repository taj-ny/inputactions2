{
  andromeda,
  cmake,
  extra-cmake-modules,
  qttools,
  stdenv,
  wrapQtAppsHook,
  ...
}:

stdenv.mkDerivation {
  pname = "inputactions";
  version = "1.0.0";

  src = ./..;

  nativeBuildInputs = [
    cmake
    extra-cmake-modules
    wrapQtAppsHook
  ];

  buildInputs = [
    andromeda
    qttools
  ];
}
