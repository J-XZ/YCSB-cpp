# CXLKV Trace Generator

This branch adds a lightweight `trace` DB binding. It does not connect to any
database. It reuses YCSB-cpp workload generation and writes CXLKV trace files:

```text
<output>/load/worker0.txt
<output>/workloadc/worker0.txt
```

Each worker file uses the CXLKV trace syntax documented by the parent CXLKV
repository in `doc/trace/README.md`:

```text
<OP> <KEY_LEN> <LEN><KEY>
```

`Insert` and `Update` become `PUT`; `Read` becomes `GET`; `Scan` becomes
`SCAN`; `Delete` becomes `DELETE`. PUT values are not stored in the trace; the
`LEN` field is the generated YCSB value byte count.

## One-Shot Generation

```bash
scripts/generate_cxlkv_trace.sh \
  --output-dir /tmp/cxlkv_ycsb_c \
  --nodes 3 \
  --threads-per-node 3 \
  --record-count 30000 \
  --operation-count 30000 \
  --field-length 64 \
  --force
```

The script builds `ycsb` with CMake if needed, then writes:

- `load/worker0.txt` ... `load/worker8.txt`
- `workloadc/worker0.txt` ... `workloadc/worker8.txt`
- `manifest.txt`

For CXLKV e2e replay with 3 VMs and 3 workers per VM:

- VM0 uses `trace_first=0`, `trace_workers=3`
- VM1 uses `trace_first=3`, `trace_workers=3`
- VM2 uses `trace_first=6`, `trace_workers=3`

The default key prefix is `user`. Do not use a key prefix that starts with a
digit; the parent CXLKV parser treats the key as starting immediately after the
decimal `LEN` field.
