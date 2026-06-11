#!/bin/bash

usuario=$(whoami)

if [ $usuario != "root" ]; then
  echo "El script debe ejecutarse como superusuario"
  echo "El usuario actual es: $usuario"
  exit
fi

path_include=/usr/include/
subpath=$(basename `pwd`)
path_original=`pwd`
path_include=$path_include$subpath

ln -s $path_original $path_include