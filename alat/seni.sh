W=$1;H=$2;AA=$3;O=$4;mkdir -p $O
CAMN="-2.7,1.25,5.2,0.38,0.84,0,2.4"
t(){ export TEMA=$2; CAM=$CAMN ./rt 0 $W $H $AA 0 > $O/$1-nyamuk.ppm; ./rt 1 $W $H $AA > $O/$1-bakteria.ppm; ./rt 2 $W $H $AA > $O/$1-lepto.ppm; ./rt 3 $W $H $AA > $O/$1-virus.ppm; }
t merah .27,.012,.008,2.6,.32,.12
t biru .010,.055,.26,.30,1.35,2.9
t hijau .015,.17,.045,.75,2.6,.30
t ungu .13,.018,.27,2.5,.35,2.4
t songket .13,.075,.012,2.7,1.45,.30
CAM=$CAMN ./rw 0 $W $H $AA 0 > $O/putih-nyamuk.ppm; ./rw 1 $W $H $AA > $O/putih-bakteria.ppm; ./rw 2 $W $H $AA > $O/putih-lepto.ppm; ./rw 3 $W $H $AA > $O/putih-virus.ppm
