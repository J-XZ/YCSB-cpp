# CXLKV Trace Generator

This branch adds a lightweight `trace` DB binding. It does not connect to any
database. It reuses YCSB-cpp workload generation and writes CXLKV trace files:

```text
<output>/load/worker0.txt
<output>/<run-name>/worker0.txt
```

Each worker file uses the CXLKV trace syntax documented by the parent CXLKV
repository in `doc/trace/README.md`:

```text
<OP> <KEY_LEN> <LEN><KEY>
```

`Insert` and `Update` become `PUT`; `Read` becomes `GET`; `Scan` becomes
`SCAN`; `Delete` becomes `DELETE`. PUT values are not stored in the trace; the
`LEN` field is the generated YCSB value byte count.
`Update` can also be modeled as `GET` followed by `PUT` by setting
`trace.update_reads_before_write=true` (for example with
`--update-read-before-write` in `generate_cxlkv_trace.sh`).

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

- `load/worker0.txt` ... `load/worker{total-1}.txt`
- `<run-name>/worker0.txt` ... `<run-name>/worker{total-1}.txt`
  (default run-name is the workload filename, e.g. `workloadc`)
- `manifest.txt` (includes `run_name`, `load_dir`, `run_dir`)

## Run Name

Use `--run-name NAME` to control the run phase output directory:

```bash
scripts/generate_cxlkv_trace.sh \
  --output-dir /tmp/traces \
  --workload workloads/workloada \
  --run-name workloada \
  --phase both --force
```

This produces:

- `load/worker0.txt` ... `load/worker{total-1}.txt`
- `workloada/worker0.txt` ... `workloada/worker{total-1}.txt`

## CXLKV E2E Integration

Set the corresponding `phases` in the e2e_trace JSONC config:

```jsonc
"phases": {
  "load": {
    "trace_dir": "path/to/generated/ycsb_c/load"
  },
  "workloadc": {
    "trace_dir": "path/to/generated/ycsb_c/workloadc"
  }
}
```

Node-to-trace assignment is derived from `vm.count` and `trace_workers_per_vm`
automatically, or can be overridden with explicit `nodes` entries.

The default key prefix is `user`. Do not use a key prefix that starts with a
digit; the parent CXLKV parser treats the key as starting immediately after the
decimal `LEN` field.
