compile=1
single_exe=0
folder_exe=0

HERE=`pwd` 
DATA_DIR="../data/"                       #data folder wrt bin/
FILE_TEST="R2019_12_02-17_39_43-000.aqs"  #file to be analysed
export PYTHONPATH="./:./pydraw/"

if [ $compile==1 ]
then
	mkdir bin obj
	cd $HERE/monitor
	make clean
	make
fi

cd $HERE/bin

if [ $single_exe==1 ]
then
	./T2KMonitor -i $DATA_DIR $FILE_TEST
fi

if [ $folder_exe==1 ]
then
	for thefile in "$INPUT_DIR"/*; do
	    echo "Analyzing $thefile"
	    ./T2KMonitor -i $DATA_DIR $thefile --no-pydraw
	done
fi

cd $HERE
