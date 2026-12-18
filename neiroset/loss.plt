set xlabel "epoch"
set ylabel "loss"
set title "Validation loss vs epoch"

plot "loss.txt" using 1:2 with lines lw 2 title "validation"

