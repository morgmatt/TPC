compile=1
execute=0

this_folder=`pwd` 
data_folder="{$this_folder}../data/"      #data folder wrt bin/
file_test="R2019_12_02-17_39_43-000.aqs"  #file to be analysed
export PYTHONPATH="./:./pydraw/"

if [ $compile==1 ]
then
	mkdir bin obj
	cd $this_folder/monitor
	make clean
	make
fi

cd $this_folder/bin

if [ $execute==1 ]
then
	./T2KMonitor -i $data_folder $file_test
fi
cd $here
