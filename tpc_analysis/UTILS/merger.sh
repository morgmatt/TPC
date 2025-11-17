HERE=`pwd` 
BASENAME="R2025_04_03-19_29_00"
DATA_DIR="data"

for thefile in $(ls "${DATA_DIR}/${BASENAME}-"*.aqs | sort -V);
do
    cat "$thefile" >> "${DATA_DIR}/${BASENAME}-merged.aqs"
done