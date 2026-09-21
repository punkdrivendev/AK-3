#/bin/bash
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"

find "$SCRIPT_DIR" -mindepth 1 -maxdepth 1 -type d -exec du -sk {} + \
    | sort -nr \
    | head -n 3 \
    | sort -n \
    | while IFS=$'\t' read -r size dir; do
        printf "%s KB\t%s\n" "$size" "$(basename "$dir")"
      done
