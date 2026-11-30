#!/bin/bash
PATH=/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin
FECHA=$(date +%F)
ARCHIVO="/home/parra/datos_hidroponia.csv"
mariadb -h 127.0.0.1 -u raspi -p<TU_CONTRASENA> cibnor -B -e "SELECT id, temp_ambiente, humedad_ambiente, temp_agua, fecha FROM datos_hidroponia ORDER BY id ASC;" | tr '\t' ',' > "$ARCHIVO"
rclone copyto "$ARCHIVO" "Colmena:Hidroponia/datos_hidroponia_${FECHA}.csv"
