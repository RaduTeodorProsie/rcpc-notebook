# Name: Hash
# Description: Checks that a snippet was typed correctly: type the
#   line below into `hash.sh`, run it on what you typed, and
#   compare with the six characters next to the snippet's title.
#   Whitespace is ignored. Don't type comments: they are not in
#   the hash. Lines ending in `//!` are left out, so end the
#   grey lines (things to edit, like `MOD`) with `//!` and
#   change them freely. `d41d8c` means nothing was hashed.
# Usage: sh hash.sh sol.cpp    # the whole file
#   sh hash.sh            # paste, then Ctrl-D
#   sed -n 40,75p sol.cpp | sh hash.sh
grep -v //! $1 | tr -d '[:space:]' | md5sum | cut -c-6
