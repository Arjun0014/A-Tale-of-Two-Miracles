#!/usr/bin/env bash
# bake sheets that are absent from the current cache: BIN, SUMI_CACHE, Q, THREADS
cd "$(dirname "$0")/.."; m=$("${BIN:-bin/miracles}" list | grep unbaked | awk '{print $1}' | grep -vE '^(folk_|study_|w_test)'); [ -z "$m" ] || "${BIN:-bin/miracles}" bake $m --q "${Q:-1}" --threads "${THREADS:-4}" | tail -1
