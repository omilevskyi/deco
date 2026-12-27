# Demos Commander (deco) is an text-mode file manager for Unix systems

[![License](https://img.shields.io/badge/License-BSD%203--Clause-blue.svg)](https://raw.githubusercontent.com/omilevskyi/deco/refs/heads/main/LICENSE.txt)
[![Release](https://img.shields.io/github/release/omilevskyi/deco.svg)](https://github.com/omilevskyi/deco/releases/latest)
[![Powered by: nFPM](https://img.shields.io/badge/Powered%20by-nFPM-green.svg)](https://github.com/goreleaser/nfpm)
[![Powered by: Cosign](https://img.shields.io/badge/Powered%20by-Cosign-blue.svg)](https://docs.sigstore.dev/quickstart/quickstart-cosign/)

The main interface consists of two panels, which display the file system.
It is used in a similar way to many other programs run in the Unix shell.
Arrow keys control file selection, the insert key is used to select files
(but not directories), and the function keys perform operations such as
renaming, editing and copying files.

Sources are distributed freely under the terms of MIT license.

## Build and Install

```sh
git clone https://github.com/omilevskyi/deco
```

```sh
cd deco
```

```sh
cmake -B build
```

```sh
make -C build
```

```sh
make -C build install
```

## Verification of the authenticity

```sh
export VERSION=3.9.2
```

```sh
curl --fail --show-error --silent --location --remote-name \
  "https://github.com/omilevskyi/deco/releases/download/v${VERSION}/CHECKSUM_${VERSION}.sha256.sigstore.json"
```

```sh
cosign verify-blob \
  --certificate-identity https://github.com/omilevskyi/deco/.github/workflows/release.yml@refs/heads/main \
  --certificate-oidc-issuer https://token.actions.githubusercontent.com \
  --bundle "CHECKSUM_${VERSION}.sha256.sigstore.json" \
  "https://github.com/omilevskyi/deco/releases/download/v${VERSION}/CHECKSUM_${VERSION}.sha256"
```
