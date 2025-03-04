ps axf | grep skaa-uartd | grep -v grep | awk '{print "kill -s 2 " $1}' | sh
# SIGINT