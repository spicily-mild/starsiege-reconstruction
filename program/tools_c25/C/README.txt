C25 key C probes (cap and assignment). Run: .venv/bin/python -I recon/program/tools_c25/C/sN_*.py  (each compiles generated functions
with the project flags into work/c25_C/ and prints one table; c25lib.py is the shared compile/classify library).
s1_cap s2_cap2 s14_cap_seq: the cap. s3_order: rank -> register order. s4_spill s5_prio s5b_thresh s12_greedy: spill/colouring.
s6_weights (env AFIRST=1 NA=n KINDS=a,b): weight of one use by context. s8_copy: parameter copies. s9_live: liveness sharing.
s10_slots: frame slots. s11_misc / s11b_this: min uses, ebp frame, param/this weight. s13_loop: shape of a spilled pointer.
