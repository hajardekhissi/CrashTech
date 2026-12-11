all: crashTech

year_data.o: YEAR_DATA/year_data.c YEAR_DATA/year_data.h
	gcc -c YEAR_DATA/year_data.c -o year_data.o

age_data.o: AGE_DATA/age_data.c AGE_DATA/age_data.h
	gcc -c AGE_DATA/age_data.c -o age_data.o

crash_data.o: CRASH_DATA/crash_data.c CRASH_DATA/crash_data.h
	gcc -c CRASH_DATA/crash_data.c -o crash_data.o

main.o: MAIN/main.c YEAR_DATA/year_data.h AGE_DATA/age_data.h CRASH_DATA/crash_data.h
	gcc -c MAIN/main.c -o main.o

crashTech: main.o year_data.o age_data.o crash_data.o
	gcc main.o year_data.o age_data.o crash_data.o -o crashTech

# Suppression des fichiers de compilation
clean:
	rm -f main.o year_data.o age_data.o crash_data.o
	rm -f crashTech crashTech.exe