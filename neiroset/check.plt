set xlabel "x"
set ylabel "y"


unset key
unset colorbox
set palette defined (0 "blue", 1 "red")

set multiplot layout 1,2


set size ratio -1
set title "True labels"
plot "val_pred.txt" using 1:2:3 with points pt 7 ps 1.2 lc palette

set title "Predicted, errors in black"
plot "val_pred.txt" using 1:2:4 with points pt 7 ps 1.2 lc palette, \
     "val_pred.txt" using ($3 != $4 ? $1 : 1/0):($3 != $4 ? $2 : 1/0) with points pt 7 ps 1.2 lc rgb "black"

unset multiplot
