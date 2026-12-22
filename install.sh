#!/bin/bash
set -euo pipefail

# Source: the latest release of stefdev2/VICEberg on GitHub.
# install.sh downloads that release's source, builds it, and installs VICEberg.
GITHUB_REPO="stefdev2/VICEberg"
GITHUB_API="https://api.github.com/repos/$GITHUB_REPO/releases/latest"
GITHUB_GIT="https://github.com/$GITHUB_REPO.git"

box=VICEberg
box_image=docker.io/library/archlinux:latest
box_mark=/etc/VICEberg-installer-box
box_packages=(base-devel git python rustup glslang ninja cmake unzip 7zip vulkan-headers vulkan-icd-loader
  libxcb libx11 libxshmence libxrandr wayland libpipewire libxcursor libxi libxss libxkbcommon-x11 fontconfig
  alsa-lib libpulse)
export GIT_TERMINAL_PROMPT=0 GIT_NO_REPLACE_OBJECTS=1
unset GIT_DIR GIT_WORK_TREE GIT_INDEX_FILE GIT_OBJECT_DIRECTORY GIT_ALTERNATE_OBJECT_DIRECTORIES GIT_COMMON_DIR GIT_NAMESPACE

stop() {
  printf '%s\n' "$1" >&2
  exit "${2:-12}"
}

step() {
  printf '\n==> %s\n' "$1"
}

progress() {
  if [[ $mode == --update && $report == --progress ]]; then
    printf '::VICEberg::%s\n' "$*"
  fi
}

contained() {
  [[ -e /run/.containerenv || -e /.dockerenv ]]
}

box_needed() {
  ! contained || return 1
  [[ -e /run/ostree-booted || $(. /etc/os-release && echo "${ID:-}") == steamos ]] || return 1
  local tool
  for tool in cc glslangValidator rustup cargo; do
    command -v "$tool" >/dev/null || return 0
  done
  return 1
}

enter_box() {
  command -v distrobox >/dev/null ||
    stop "Install Distrobox first: on this system VICEberg builds in a box of its own."
  local script reply reported code=0
  if [[ -f ${BASH_SOURCE[0]:-} ]]; then
    script=$(<"${BASH_SOURCE[0]}")
  elif [[ -n ${BASH_EXECUTION_STRING:-} ]]; then
    script=$BASH_EXECUTION_STRING
  else
    stop "Run install.sh from its file."
  fi
  if ! distrobox list --no-color | awk -F'|' -v box="$box" '{ gsub(/ /, "", $2) } $2 == box { found = 1 } END { exit !found }'; then
    step "Setting up the $box Distrobox to build in"
    distrobox create --yes --name "$box" --image "$box_image" --init-hooks "touch $box_mark" >&2 ||
      stop "Could not create the $box Distrobox."
  fi
  reply=$(mktemp "$HOME/.VICEberg-install.XXXXXXXX")
  trap 'rm -f -- "$reply"' EXIT
  distrobox enter -n "$box" -- bash -c '
    reply=$1; shift
    report_exit() { echo "$?" >"$reply"; }
    trap report_exit EXIT
  '"$script" install.sh "$reply" "$@" || code=$?
  if [[ $code == 1 ]] && read -r reported <"$reply"; then
    case $reported in 12|14|20|30|40) code=$reported ;; esac
  fi
  exit "$code"
}

own_box() {
  [[ ${CONTAINER_ID:-} == "$box" ]] && contained || return 1
  [[ -e $box_mark ]] && command -v pacman >/dev/null && return 0
  printf 'The %s Distrobox was not made by this installer, so it installs nothing in it.\n' "$box" >&2
  return 1
}

box_tools() {
  local listed lacking
  listed=$(pacman -T "${box_packages[@]}") && return 0
  mapfile -t lacking <<<"$listed"
  step "Installing the build tools in the $box Distrobox"
  sudo -n pacman -Syu --needed --noconfirm "${lacking[@]}" >&2 || stop "Could not install the build tools."
}

# The tag of the latest GitHub release. GitHub releases are the source of truth,
# so no signature verification is needed: the release itself is the artifact.
fetch_release_tag() {
  local tag
  tag=$(curl -fsS --max-time 60 "$GITHUB_API" 2>/dev/null |
    python3 -c 'import sys,json
try:
    print(json.load(sys.stdin).get("tag_name",""))
except Exception:
    sys.exit(1)
') || stop "Could not read the latest release from GitHub ($GITHUB_API)."
  [[ -n $tag ]] || stop "GitHub's latest release has no tag."
  printf '%s\n' "$tag"
}

repository() {
  [[ $(git -C "$1" rev-parse --is-inside-work-tree --show-prefix 2>/dev/null) == true ]]
}

# Fetch (or reuse) the release tag's source into $src.
fetch_source() {
  local tag="$1"
  progress verify "${tag:0:12}"
  if repository "$src" && git -C "$src" rev-parse --verify -q --verify "$tag^{commit}" >/dev/null 2>&1; then
    git -C "$src" checkout -q -f --detach "$tag" 2>/dev/null && return
  fi
  rm -rf "$src"
  git init -q "$src"
  git -C "$src" remote add origin "$GITHUB_GIT" >/dev/null
  git -C "$src" fetch -q --depth=1 --no-tags --no-recurse-submodules origin "refs/tags/$tag" ||
    stop "Could not fetch release $tag from GitHub ($GITHUB_GIT)."
  git -C "$src" checkout -q -f --detach FETCH_HEAD ||
    stop "Cannot check out release $tag."
}

installed_commit() {
  local current
  current=$(readlink -f "$data/current") || return 1
  current=${current##*/}
  current=${current%%-*}
  [[ $current =~ ^[a-f0-9]{12}$ ]] && git -C "$src" rev-parse --verify -q "$current^{commit}"
}

require_build_tools() {
  if ! command -v cc >/dev/null; then
    local id
    for id in $(. /etc/os-release && echo "${ID:-} ${ID_LIKE:-}"); do
      case $id in
        arch | cachyos | manjaro | endeavouros) stop "Install GCC first: sudo pacman -S --needed gcc" ;;
        fedora | nobara | rhel | centos) stop "Install GCC first: sudo dnf install gcc" ;;
        debian | ubuntu | linuxmint | pop) stop "Install GCC first: sudo apt install gcc" ;;
      esac
    done
    stop "Install a C compiler first."
  fi
  if [[ -f $src/crates/VICEberg-gpu/build.rs ]] && ! command -v glslangValidator >/dev/null; then
    local id
    for id in $(. /etc/os-release && echo "${ID:-} ${ID_LIKE:-}"); do
      case $id in
        arch | cachyos | manjaro | endeavouros) stop "Install glslang: sudo pacman -S --needed glslang" ;;
        fedora | nobara | rhel | centos) stop "Install glslang: sudo dnf install glslang" ;;
        debian | ubuntu | linuxmint | pop) stop "Install glslang: sudo apt install glslang-tools" ;;
      esac
    done
    stop "Install glslangValidator to compile the shaders."
  fi
  if ! command -v rustup >/dev/null || ! command -v cargo >/dev/null; then
    stop "Install Rustup first: https://rustup.rs"
  fi
}

clean_builds() {
  [[ -d $data/target && ! -L $data/target ]] || return 0
  local command=(cargo clean --release --workspace --locked --offline --manifest-path "$src/Cargo.toml" --target-dir "$data/target")
  step "Removing earlier builds: ${command[*]}"
  (cd "$src" && "${command[@]}") >&2 || printf 'Earlier builds were not removed.\n' >&2
}

# Builds before on-demand mod builds take no --source: build their mods here, as they expect.
install_older() {
  local id mods=()
  for id in villain-wear cheat-menu; do
    grep -q "\"mods/$id\"" "$src/Cargo.toml" && mods+=(-p "$id")
  done
  if ((${#mods[@]})); then
    step "Building built-in mods"
    (cd "$src" && CARGO_TARGET_DIR=$data/target cargo build --release --locked "${mods[@]}") || stop "Build failed." 40
  fi
  local kerosene=()
  if [[ -f $src/mods/kerosene/Cargo.toml ]] && build_kerosene; then
    kerosene=(--kerosene "$src/mods/kerosene")
  fi
  "$data/target/release/VICEberg" install ${kerosene[@]+"${kerosene[@]}"} || stop "Installation failed." 40
}

build_kerosene() {
  local cxx=${CXX:-c++}
  if ! command -v "${cxx%% *}" >/dev/null; then
    printf 'No C++ compiler found, so Kerosene is not installed.\n' >&2
    return 1
  fi
  step "Building Kerosene"
  (cd "$src" && CARGO_TARGET_DIR=$data/target cargo build --release --locked -p kerosene) && return
  printf 'Kerosene did not build, so it is not installed.\n' >&2
  return 1
}

build_release() {
  local tag="$1"
  require_build_tools
  progress build
  [[ $clean == false ]] || clean_builds
  step "Building VICEberg"
  (cd "$src" && CARGO_TARGET_DIR=$data/target cargo build --release --locked -p VICEberg) || stop "Build failed." 40
  "$data/target/release/VICEberg" --version >/dev/null || stop "The new build does not start." 40
  progress install
  # Cheat Menu, Villain Wear and Kerosene build here only when switched on; the launcher builds
  # the others when a player switches them on.
  if [[ $("$data/target/release/VICEberg" install --help 2>/dev/null) == *--source* ]]; then
    "$data/target/release/VICEberg" install --source "$src" || stop "Installation failed." 40
  else
    install_older
  fi
  printf '%s\n' "$tag" > "$data/.release"
}

quoted() {
  local path="$1"
  python3 - "$path" <<'PY' || stop "$path: an application shortcut cannot name this path"
import sys
p = sys.argv[1]
if any(ord(c) < 32 for c in p):
    sys.exit(1)
print('"' + p.replace('%', '%%').replace('\\', '\\\\').replace('"', '\\"').replace('$', '\\$').replace('`', '\\`') + '"', end='')
PY
}

desktop_home() {
  python3 - <<'PY'
import os
print(os.environ.get("XDG_DATA_HOME") or os.path.join(os.path.expanduser("~"), ".local/share"))
PY
}

current() {
  printf '%s' "$data/current"
}

shortcut() {
  local exe="$1" home entry title_entry launch_cmd
  home=$(desktop_home)
  entry="$home/applications/VICEberg.desktop"
  title_entry="$home/applications/VICEberg-title.desktop"
  mkdir -p "$(dirname "$entry")"
  launch_cmd=$(quoted "$exe")
  # Let desktops resolve the running title without adding a second menu item.
  printf '[Desktop Entry]\nType=Application\nName=VICEberg Title\nExec=%s run\nIcon=VICEberg-title\nNoDisplay=true\nStartupWMClass=VICEberg-title\nTerminal=false\n' \
    "$launch_cmd" > "$title_entry"
  printf '[Desktop Entry]\nType=Application\nName=VICEberg Launcher\nComment=Set up and run the title\nExec=%s gui\nIcon=VICEberg\nCategories=Game;\nStartupWMClass=VICEberg\nTerminal=false\n' \
    "$launch_cmd" > "$entry"
}

has_shortcut() {
  [[ -f "$(desktop_home)/applications/VICEberg.desktop" ]]
}

add_shortcut() {
  shortcut "$(current)/VICEberg"
}

remove_shortcut() {
  local home
  home=$(desktop_home)
  rm -f -- "$home/applications/VICEberg.desktop" "$home/applications/VICEberg-title.desktop"
}

installed() {
  [[ -x "$(current)/VICEberg" ]]
}

main() {
  [[ $(uname -sm) == 'Linux x86_64' ]] || stop "VICEberg runs on x86-64 Linux, and this is $(uname -sm)"
  [[ $(id -u) != 0 ]] || stop "Run this as your own user, not as root."
  local data=${XDG_DATA_HOME:-}
  [[ $data == /* ]] || data=$HOME/.local/share
  data=$data/VICEberg
  local src=$data/src mode=install report= clean=false release=
  local args=("$@")
  case ${1:-} in
    install | --check | --update) mode=$1; shift ;;
  esac
  for option; do
    case $option in
      --progress) report=--progress ;;
      --clean-builds) [[ $mode != --check ]] || stop "Cleaning builds requires an update."; clean=true ;;
      *) stop "Unknown update option: $option" ;;
    esac
  done
  PATH=${CARGO_HOME:-$HOME/.cargo}/bin:$PATH
  if [[ $mode != --check ]] && own_box; then
    box_tools
  fi
  for tool in git timeout flock awk curl python3; do
    command -v "$tool" >/dev/null || stop "Install $tool first."
  done
  if [[ $mode != --check ]]; then
    mkdir -p "$data"
    exec 9>>"$data/update.lock"
    flock -n 9 || stop "Another update is running." 14
    if [[ -d $src/target && ! -L $src/target && ! -e $data/target ]]; then
      mv -T "$src/target" "$data/target" 2>/dev/null || :
    fi
  fi
  [[ $mode != install ]] || step "Looking for the latest release"
  release=$(fetch_release_tag)
  fetch_source "$release"
  build_release "$release"
  progress confirm
  installed || stop "The installed version does not match the fetched release." 40
  [[ $mode == install ]] || return 0
  exec 9>&-
  if [[ -n ${WAYLAND_DISPLAY:-}${DISPLAY:-} ]]; then
    setsid -f "$(current)/VICEberg" gui </dev/null >/dev/null 2>&1
    step "VICEberg is open, and it is in your application menu from now on"
  else
    step "VICEberg is in your application menu"
  fi
}

main "$@"
