# Paket

## Table of Contents
- [Description](#description)
- [Sample Package Descriptor](#sample-package-descriptor)
- [Command-Line Interface Tool](#command-line-interface-tool)
- [Config](#config)

## Description
Paket is a versatile package manager that is not restricted to any specific programming language.

## Sample Package Descriptor
See [sample/paket.yaml](sample/paket.yaml).

## Command-Line Interface Tool

### Installation
```bash
$ git clone https://git.sr.ht/~klahr/paket
$ cd paket
$ mkdir build
$ cd build
$ cmake ..
$ make
$ sudo make install
```
```bash
$ sudo make uninstall # Uninstall.
```

### Help
```bash
$ paket --help
OVERVIEW: paket

USAGE: paket <command> [arguments]

COMMANDS:
  add
  get
  help
  info
  release
  remove
  test
  upgrade
  version
```
### Add
```bash
$ paket add https://git.sr.ht/~klahr/bunten@1.0.0
added com.example.bunten-dep 1.0.0
```

### Get
```bash
$ paket get https://git.sr.ht/~klahr/bunten-dep@1.0.0
got com.example.bunten-dep 1.0.0
```

### Info
```bash
$ paket info
package com.example.bunten
url https://git.sr.ht/~klahr/bunten
version 1.0.0
dependency https://git.sr.ht/~klahr/bunten-dep 1.0.0
dependency https://git.sr.ht/~klahr/bunten-dep 1.0.0
```

### Init
```bash
$ paket init --package com.example.bunten
```

### Remove
```bash
$ paket remove com.example.buntent-dep 
removed com.example.bunten-dep
```

### Test
```bash
$ paket test
```

### Upgrade
```bash
$ paket upgrade --package com.example.bunten-dep
upgraded com.example.buntent-dep 1.0.0 -> 1.1.0
```

### Version
```bash
$ paket version
1.0.0 2024-04-06T12:32:23Z00:00
```

### Error
```bash
$ paket something
err -334: `something` is not a valid command
```

## Config
```bash
~/.config/paket/config
```
```toml
[core]
cache = ~/.cache/paket
```
### core.cache
```
.
├─ com.example/
│  ├─ bunten@1.0.0/
│  │  └─ package.yaml
│  ├─ buntent-dep@1.0.0/
│  │  └─ package.yaml
│  ├─ buntent-dep@1.1.0/
│  │  └─ package.yaml
│  └─ buntent-linux-dep@master/
│     └─ package.yaml
└─ ...
```

## Maintainers
[~klahr](https://sr.ht/~klahr)

## Contributing
We enthusiastically encourage and welcome contributions.
