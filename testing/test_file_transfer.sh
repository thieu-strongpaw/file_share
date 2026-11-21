#!/usr/bin/env bash
set -eu

cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
repo_dir=$(cd .. && pwd)
server_pid=
work_dir=

cleanup() {
    status=$?
    if [[ -n "$server_pid" ]]; then
        kill "$server_pid" 2>/dev/null || true
        wait "$server_pid" 2>/dev/null || true
    fi
    if [[ -n "$work_dir" ]]; then
        rm -rf -- "$work_dir"
    fi
    if (( status != 0 )); then
        printf 'FAIL: file transfer test failed\n'
    fi
}
trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

make -C "$repo_dir" >&2
work_dir=$(mktemp -d -- "$PWD/.file-transfer.XXXXXXXX")
mkdir -- "$work_dir/share" "$work_dir/download"
test_file=test-file.txt
printf 'fs_share file transfer test\n' > "$work_dir/share/$test_file"

FS_SHARE_HOST=127.0.0.1 FS_SHARE_DIR="$work_dir/share" \
    stdbuf -oL "$repo_dir/server/src/fs_share" > "$work_dir/server.log" 2>&1 &
server_pid=$!

server_ready() {
    kill -0 "$server_pid" 2>/dev/null &&
        grep -Fxq 'Waiting for connection...' "$work_dir/server.log"
}

for ((attempt = 0; attempt < 50; attempt++)); do
    if server_ready || ! kill -0 "$server_pid" 2>/dev/null; then
        break
    fi
    sleep 0.1
done
if ! server_ready; then
    printf 'fs_share did not start on 127.0.0.1:49701\n' >&2
    cat -- "$work_dir/server.log" >&2
    exit 1
fi

if ! (cd -- "$work_dir/download" &&
    timeout 5s "$repo_dir/client/src/fs_request" 127.0.0.1 "$test_file") >&2; then
    cat -- "$work_dir/server.log" >&2
    exit 1
fi

cmp -- "$work_dir/share/$test_file" "$work_dir/download/$test_file" >&2
printf 'PASS: downloaded %s matches the original\n' "$test_file"
