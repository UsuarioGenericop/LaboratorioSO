#!/bin/bash

c=0

./my_head
if [ $? -eq 0 ]; then
    echo "Head sense arguments: Falla."
else
    c=$((c+1))
fi

./my_head -n 20
if [ $? -eq 0 ]; then
    echo "Head sense arxiu: Falla."
else
    c=$((c+1))
fi
        
./my_head -n ca-net.csv
if [ $? -eq 0 ]; then
    echo "Head sense línia: Falla."
else
    c=$((c+1))          
fi

./my_head ca-net.csv > prova_default_head.csv
head ca-net.csv > prova_head.csv
cmp prova_default_head.csv prova_head.csv
if [ $? -eq 0 ]; then
    echo "Head default: Passat."
    c=$((c+1))
else
    echo "Head default: Falla."
fi

./my_head -n 20 ca-net.csv > prova_my-head_20.csv
head -n 20 ca-net.csv > prova_head_20.csv
cmp prova_my-head_20.csv prova_head_20.csv
if [ $? -eq 0 ]; then
    echo "Head 20: Passat."
    c=$((c+1))
else
    echo "Head 20: Falla."
fi

./my_head -n 60 ca-net.csv > prova_my-head_60.csv
head -n 60 ca-net.csv > prova_head_60.csv
cmp prova_my-head_60.csv prova_head_60.csv
if [ $? -eq 0 ]; then
    echo "Head final arxiu: Passat."
    c=$((c+1))
else
    echo "Head final arxiu: Falla."
fi

./my_tail
if [ $? -eq 0 ]; then
    echo "Tail sense arguments: Falla."
else
    c=$((c+1))
fi  

./my_tail -n 20
if [ $? -eq 0 ]; then
    echo "Tail sense arxiu: Falla."
else
    c=$((c+1))
fi  

./my_tail -n ca-net.csv
if [ $? -eq 0 ]; then
    echo "Tail sense línia: Falla."
else 
    c=$((c+1))
fi

./my_tail ca-net.csv > prova_default_tail.csv
tail ca-net.csv > prova_tail.csv
cmp prova_default_tail.csv prova_tail.csv
if [ $? -eq 0 ]; then
    echo "Tail default: Passat."
    c=$((c+1))
else
    echo "Tail default: Falla."
fi

./my_tail -n 20 ca-net.csv > prova_my-tail_20.csv
tail -n 20 ca-net.csv > prova_tail_20.csv
cmp prova_my-tail_20.csv prova_tail_20.csv
if [ $? -eq 0 ]; then
    echo "Tail 20: Passat."
    c=$((c+1))
else
    echo "Tail 20: Falla."
fi

./my_tail -n 60 ca-net.csv > prova_my-tail_60.csv
tail -n 60 ca-net.csv > prova_tail_60.csv
cmp prova_my-tail_60.csv prova_tail_60.csv
if [ $? -eq 0 ]; then
    echo "Tail començament arxiu: Passat."
    c=$((c+1))  
else
    echo "Tail començament arxiu: Falla."
fi

echo "Total de proves passades (/12): $c"

rm  prova_default_head.csv prova_head.csv prova_my-head_20.csv prova_head_20.csv prova_my-head_60.csv prova_head_60.csv
rm  prova_default_tail.csv prova_tail.csv prova_my-tail_20.csv prova_tail_20.csv prova_my-tail_60.csv prova_tail_60.csv
