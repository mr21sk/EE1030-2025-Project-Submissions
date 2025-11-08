How to run code
Step 1-Run outputpgm.c to convert jpg/pgm to pgm
gcc outputpgm.c -o outputpgm 
./outputpgm "../../figs/originalfigs/x.jpg" "../../figs/pgm/x.pgm"
Step 2-Run main.c to output reconstructed pgm
gcc main.c matops.c pgmio.c poweriteration.c -lm -o main
./main "../../figs/pgm/x.pgm" "../../figs/pgm/xk.pgm" k
Step 3-Run inputpgm.c to convert pgm to final reconstructed image
gcc inputpgm.c -o inputpgm
./inputpgm "../../figs/pgm/xk.pgm" "../../figs/finalfigs/xk.jpg"

