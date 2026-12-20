set xlabel "epoch"
set ylabel "loss"
set title "Loss vs epoch"
set key top right
set grid

plot "loss.txt" using 1:2 with lines lw 2 title "train", \
     "loss.txt" using 1:3 with lines lw 2 title "validation"


