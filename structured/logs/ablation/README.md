Ablation of the two prunings of `t2.cpp`, sweep up to y = 1200 (n ≤ 74):

    T2_NOVC=1           ./t2 sweep DIR 1200   # vertex-cover bound off
    T2_NODOM=1          ./t2 sweep DIR 1200   # dominance off
    T2_NOVC=1 T2_NODOM=1 ./t2 sweep DIR 1200  # both off

The four `thresholds_*.txt` files give identical (n, L_n) for n = 2..74; the last line of each `run_*.txt` shows the cumulative time.
