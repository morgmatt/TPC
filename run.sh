compile=1
single_exe=0
folder_exe=1

HERE=`pwd` 
DATA_DIR="../data/laserTPC/"                       #data folder wrt bin/
FILE_TEST="R2025_05_20-19_25_45-000.aqs"  #file to be analysed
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
	./T2KMonitor -i $DATA_DIR $FILE_TEST --no-pydraw
fi

if [ $folder_exe==1 ]
then
	for thefile in $DATA_DIR*; 
	do
		thename=$(basename "$thefile")
	    echo "Analyzing file $thename in $DATA_DIR"
	    ./T2KMonitor -i $DATA_DIR $thename --no-pydraw
	done
fi

cd $HERE
