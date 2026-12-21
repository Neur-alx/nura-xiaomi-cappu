# Staging patches for Mesa `main` (do NOT apply to Mesa 26.3.2)

These three commits from `t-chamb/mesa` (`pvr-gx6250-pdsc-fixes`, based on `a9441627c9a`) fix the PowerVR GX6250 PDSC regression introduced on Mesa `main` after `af31a58a7f0e` (`pvr: convert descriptor program to pdsc`), `5461852c06a8` (`pvr: convert kick usc program to pdsc`), and `a45a3bf34ef1` (`pvr: convert sync programs to pdsc`).

- `0001-pvr-keep-PDS-temps-out-of-the-descriptor-program.patch` (`03d89a8`)
- `0002-pvr-end-the-USC-kick-program-with-its-DOUTU.patch` (`bc5cf04`)
- `0003-pvr-issue-the-compute-fence-from-the-main-task-only.patch` (`c1c86c6`)

They are **not** needed for and **must not** be applied to the current Mesa `26.3.2` build (`mesa-26.3.2` does not include those PDSC commits; see `.pick_status.json`). Keep them staged here until rebasing onto a Mesa `main` commit after `af31a58a7f0e`.
