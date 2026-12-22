{
  description = "ICEBERG: the title on Linux over patched RADV";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    rust-overlay = {
      url = "github:oxalica/rust-overlay";
      inputs.nixpkgs.follows = "nixpkgs";
    };
  };

  outputs =
    {
      self,
      nixpkgs,
      rust-overlay,
    }:
    let
      system = "x86_64-linux";
      pkgs = import nixpkgs {
        inherit system;
        overlays = [ rust-overlay.overlays.default ];
      };
      inherit (pkgs) lib;

      # The one toolchain pin is rust-toolchain.toml.
      rust = pkgs.rust-bin.fromRustupToolchainFile ./rust-toolchain.toml;
      rustPlatform = pkgs.makeRustPlatform {
        cargo = rust;
        rustc = rust;
      };

      cargoDeps = rustPlatform.importCargoLock { lockFile = ./Cargo.lock; };
      experimentRust = pkgs.symlinkJoin {
        name = "ICEBERG-rust";
        paths = [ rust ];
        postBuild = ''
          mkdir -p $out/etc/ICEBERG
          substitute ${cargoDeps}/.cargo/config.toml $out/etc/ICEBERG/cargo.toml \
            --replace-fail '"cargo-vendor-dir"' '"${cargoDeps}"'
        '';
      };

      # What `ICEBERG setup` builds patched RADV against (apps/ICEBERG/src/setup/mesa.rs).
      # libxrender is here for its header: Xrandr.h includes it and xrandr.pc does not name it.
      mesaLibs = with pkgs; [
        expat
        libdrm
        libx11
        libxau
        libxcb
        libxdmcp
        libxext
        libxrandr
        libxrender
        libxshmfence
        systemd
        wayland
        wayland-protocols
        wayland-scanner
        xorgproto
        zlib
        zstd
      ];

      # What `ICEBERG setup` and `ICEBERG run` start by name.
      runtimeTools = with pkgs; [
        experimentRust
        bash
        binutils
        bison
        bubblewrap
        coreutils
        curl
        flex
        gcc
        git
        glslang
        gnumake
        gnutar
        ninja
        pkg-config
        python3
        systemd
        wayland-scanner
      ];

      # What is opened by name at run time: the Vulkan loader, the window system and the audio sinks.
      runLibs = with pkgs; [
        alsa-lib
        fontconfig
        libglvnd
        libpulseaudio
        libx11
        libxcb
        libxcursor
        libxi
        libxkbcommon
        libxrandr
        pipewire
        vulkan-loader
        wayland
      ];

      # A RADV built by `ICEBERG setup` gets this runpath, so it loads without LD_LIBRARY_PATH.
      mesaRunpath = "-Wl,-rpath,${lib.makeLibraryPath mesaLibs}";

      pkgConfigPath = lib.concatMapStringsSep ":" (dir: lib.makeSearchPathOutput "dev" dir mesaLibs) [
        "lib/pkgconfig"
        "share/pkgconfig"
      ];

      # ICEBERG-kernel's build.rs runs `clang -target bpf`, which nixpkgs' wrapped clang cannot do.
      bpfClang = pkgs.writeShellScriptBin "clang" ''
        exec ${pkgs.llvmPackages.clang-unwrapped}/bin/clang \
          -resource-dir ${pkgs.llvmPackages.clang}/resource-root \
          -idirafter ${pkgs.libbpf}/include \
          -idirafter ${pkgs.linuxHeaders}/include \
          "$@"
      '';

      ICEBERG = rustPlatform.buildRustPackage {
        pname = "ICEBERG";
        version = (lib.importTOML ./Cargo.toml).workspace.package.version;
        src = self;
        inherit cargoDeps;

        cargoBuildFlags = [
          "-p"
          "ICEBERG"
        ];
        doCheck = false;

        # .cargo/config.toml asks for target-cpu=native, which would tie the package to the
        # machine that built it. The released package uses x86-64-v3.
        env.RUSTFLAGS = "-C target-cpu=x86-64-v3";

        buildInputs = with pkgs; [
          sqlite
          zstd
        ];

        nativeBuildInputs = with pkgs; [
          git
          glslang
          makeWrapper
          pkg-config
        ];

        postInstall = ''
          wrapProgram $out/bin/ICEBERG \
            --suffix PATH : ${lib.makeBinPath runtimeTools} \
            --suffix PKG_CONFIG_PATH : ${pkgConfigPath} \
            --suffix CPATH : ${lib.makeSearchPathOutput "dev" "include" mesaLibs} \
            --suffix LIBRARY_PATH : ${lib.makeLibraryPath mesaLibs} \
            --prefix LD_LIBRARY_PATH : ${lib.makeLibraryPath runLibs} \
            --prefix LDFLAGS " " "${mesaRunpath}"
        '';

        meta = {
          description = "ICEBERG runner";
          license = lib.licenses.gpl3Plus;
          mainProgram = "ICEBERG";
          platforms = [ system ];
        };
      };
    in
    {
      packages.${system} = {
        default = ICEBERG;
        inherit ICEBERG;
      };

      devShells.${system}.default = pkgs.mkShell {
        packages = [ bpfClang ] ++ runtimeTools ++ [ pkgs.spirv-tools ];
        buildInputs = mesaLibs ++ [ pkgs.libbpf ];

        shellHook = ''
          export LDFLAGS="${mesaRunpath}''${LDFLAGS:+ $LDFLAGS}"
          export LD_LIBRARY_PATH="${lib.makeLibraryPath runLibs}''${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
        '';
      };

      formatter.${system} = pkgs.nixfmt;
    };
}
