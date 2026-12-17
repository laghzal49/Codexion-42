#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
"${CC:-cc}" -Wall -Wextra -Werror -pthread coders/*.c tests/startup_failures.c \
    -Wl,--wrap=pthread_mutex_init,--wrap=pthread_mutex_destroy,--wrap=pthread_create,--wrap=pthread_join \
    -o "$tmp/codexion-fault"
verify_failure() {
    status=0
    timeout 5 env "$1" "$tmp/codexion-fault" 5 800 100 50 50 2 20 fifo || status=$?
    test "$status" -eq 1
}
# 2 app mutexes, 10 dongle mutexes, and 5 coder mutexes.
i=1
while [ "$i" -le 17 ]; do
    verify_failure "FAIL_MUTEX=$i"
    i=$((i + 1))
done
verify_failure FAIL_CREATE=1
printf 'PASS: 17 mutex failures and first pthread_create failure cleaned up\n'
