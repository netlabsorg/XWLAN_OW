ECHO OFF
D:
CD D:\Projects\Network\XWLAN
bin\makeconf.cmd config\config.in compile\project.h
bin\makeconf.cmd config\config.in compile\project.cmd
bin\makeconf.cmd config\config.in src\diz\file_id.diz compile\file_id.diz
