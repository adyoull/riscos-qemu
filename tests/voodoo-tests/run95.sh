#!/bin/bash
# run95.sh NAME TEXT: Start, Run, a command line
cd /work/w; declare -A M=([" "]=spc ["\\"]=backslash [":"]=shift-semicolon ["."]=dot ["_"]=shift-minus ['"']=shift-apostrophe ["~"]=shift-grave_accent ["-"]=minus ["/"]=slash)
./mon.sh $1 "sendkey ctrl-esc"; sleep 1; ./mon.sh $1 "sendkey r"; sleep 2
for ((i=0;i<${#2};i++)); do c=${2:i:1}; k=${M[$c]:-$c}; [[ $c =~ [A-Z] ]] && k=shift-${c,,}; ./mon.sh $1 "sendkey $k"; sleep .12; done; sleep .5; ./mon.sh $1 "sendkey ret"
