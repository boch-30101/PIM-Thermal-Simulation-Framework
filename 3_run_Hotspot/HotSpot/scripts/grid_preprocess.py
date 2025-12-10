import os
import re
import sys

Frname = sys.argv[1]
regex = re.compile(r'(\d+)(\s+)(\d+.\d+)')
fr = open(Frname, 'r')
fw = open(Frname + '_', 'w')
for line in fr.readlines():
  if regex.match(line):
    fw.write(line)
    #matchobj = regex.search(line)
    #name = matchobj.group(1)
    #val = matchobj.group(3)
    #fw.write('%d %.2f,'%(int(name), float(val)-273.15))