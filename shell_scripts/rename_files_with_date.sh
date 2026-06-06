#!/bin/bash 

for file in *.cpp; 
do  
    newName=file+$(date +%F)
    mv "file" $newName
done 