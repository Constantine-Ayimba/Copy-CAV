#!/bin/bash

awk -v pickedCar=$1 '$1==pickedCar{print $0}' CarComparator
