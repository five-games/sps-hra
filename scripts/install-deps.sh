#!/usr/bin/env bash
#
# install-deps.sh: nainstaluje na Fedoře všechno, co potřebujeme k vývoji hry,
# a na konci ověří, že je všechno v pořádku. Ruční postup je v docs/SETUP.md.

set -euo pipefail

# ---------------------------------------------------------------------------
# Nastavení: seznam balíčků musí odpovídat tabulce v docs/SETUP.md, kapitola 2
# ---------------------------------------------------------------------------

PACKAGES=(
  gcc-c++
  cmake
  ninja-build
  git
  gh
  gdb
  SDL3-devel
  glm-devel
  mesa-libGL-devel
  libasan
  clang-tools-extra
  glx-utils
)

# Příkazy, které musí po instalaci existovat
TOOLS=(g++ cmake ninja git gh gdb clang-format clangd)

# Knihovny nemají vlastní příkaz, ověříme je přes rpm
LIBRARIES=(SDL3-devel glm-devel mesa-libGL-devel libasan)

# ---------------------------------------------------------------------------
# Pomocné funkce
# ---------------------------------------------------------------------------

ok() { echo "  ✅ $1"; }
fail() { echo "  ❌ $1"; }
warn() { echo "  ⚠️  $1"; }

die() {
  echo "Chyba: $1" >&2
  exit 1
}

usage() {
  cat <<EOF
Použití: $0 [--help]

Nainstaluje přes dnf balíčky potřebné pro vývoj hry:
  ${PACKAGES[*]}

Potom ověří, že existují všechny nástroje a knihovny
a že grafika umí OpenGL 3.3+.

Skript spouštěj jako normální uživatel (ne přes sudo).
Spustit ho můžeš opakovaně, už nainstalované balíčky přeskočí.
EOF
}

# ---------------------------------------------------------------------------
# Argumenty
# ---------------------------------------------------------------------------

case "${1:-}" in
-h | --help)
  usage
  exit 0
  ;;
"")
  ;;
*)
  usage >&2
  exit 1
  ;;
esac

# ---------------------------------------------------------------------------
# Kontroly před instalací
# ---------------------------------------------------------------------------

if [[ "$EUID" -eq 0 ]]; then
  die "Nespouštěj skript jako root ani přes sudo. Spusť ho normálně: ./scripts/install-deps.sh
       O heslo k sudo si řekne sám, až bude instalovat."
fi

if [[ ! -r /etc/os-release ]]; then
  die "Nenašel jsem /etc/os-release, nevím, na jakém systému běžím."
fi

# Načteme ID systému v podshellu, ať nám soubor nepřepíše vlastní proměnné
os_id=$(
  # shellcheck source=/dev/null
  . /etc/os-release
  echo "${ID:-}"
)

if [[ "$os_id" != "fedora" ]]; then
  die "Tenhle skript je jen pro Fedoru (tvůj systém: ${os_id:-neznámý}).
       Postup pro ruční instalaci najdeš v docs/SETUP.md."
fi

# ---------------------------------------------------------------------------
# Instalace
# ---------------------------------------------------------------------------

echo "Kontroluju, které balíčky chybí…"

missing_packages=()
for pkg in "${PACKAGES[@]}"; do
  if ! rpm -q "$pkg" >/dev/null 2>&1; then
    missing_packages+=("$pkg")
  fi
done

if [[ ${#missing_packages[@]} -eq 0 ]]; then
  echo "Všechny balíčky už jsou nainstalované, nic neinstaluju."
else
  echo "Budu instalovat: ${missing_packages[*]}"
  sudo dnf install "${missing_packages[@]}"
fi

# ---------------------------------------------------------------------------
# Ověření
# ---------------------------------------------------------------------------

errors=0

echo
echo "Nástroje:"
for tool in "${TOOLS[@]}"; do
  if command -v "$tool" >/dev/null 2>&1; then
    ok "$tool"
  else
    fail "$tool nenalezen"
    errors=$((errors + 1))
  fi
done

echo
echo "Knihovny:"
for lib in "${LIBRARIES[@]}"; do
  if rpm -q "$lib" >/dev/null 2>&1; then
    ok "$lib"
  else
    fail "$lib není nainstalovaná"
    errors=$((errors + 1))
  fi
done

echo
echo "Grafika:"
if gl_line=$(glxinfo -B 2>/dev/null | grep -i "core profile version"); then
  gl_version=$(grep -oE '[0-9]+\.[0-9]+' <<<"$gl_line" | head -n 1)
  gl_major=${gl_version%%.*}
  gl_minor=${gl_version#*.}

  if ((gl_major > 3 || (gl_major == 3 && gl_minor >= 3))); then
    ok "OpenGL $gl_version"
  else
    warn "OpenGL $gl_version je starší než 3.3, napiš do týmu (ovladače)."
  fi
else
  warn "Nepodařilo se zjistit verzi OpenGL (chybí grafika, třeba v kontejneru?)."
fi

# ---------------------------------------------------------------------------
# Shrnutí
# ---------------------------------------------------------------------------

echo
if [[ "$errors" -gt 0 ]]; then
  echo "❌ Něco chybí (počet chyb: $errors). Zkus skript spustit znovu,"
  echo "   nebo postupuj ručně podle docs/SETUP.md, kapitola 2."
  exit 1
fi

echo "✅ Všechno je nainstalované."
echo
echo "Co dál:"
echo "  1. Nastav git a přihlas se ke GitHubu: gh auth login (docs/SETUP.md, kapitola 3)"
echo "  2. Nainstaluj editor a rozšíření (docs/SETUP.md, kapitola 4)"
