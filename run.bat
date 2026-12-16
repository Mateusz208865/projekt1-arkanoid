set "PATH=C:\Users\mateu\Desktop\projekt infa\mingw64\bin;C:\Users\mateu\Desktop\projekt infa\SFML-3.1.0\bin;%PATH%"
"C:\Users\mateu\Desktop\projekt infa\mingw64\bin\g++" -std=c++17 -c Stone.cpp -I"C:\Users\mateu\Desktop\projekt infa\SFML-3.1.0\include"
"C:\Users\mateu\Desktop\projekt infa\mingw64\bin\g++" -std=c++17 -c Menu.cpp -I"C:\Users\mateu\Desktop\projekt infa\SFML-3.1.0\include"
"C:\Users\mateu\Desktop\projekt infa\mingw64\bin\g++" -std=c++17 -c GameState.cpp -I"C:\Users\mateu\Desktop\projekt infa\SFML-3.1.0\include"
"C:\Users\mateu\Desktop\projekt infa\mingw64\bin\g++" -std=c++17 -c Game.cpp -I"C:\Users\mateu\Desktop\projekt infa\SFML-3.1.0\include"
"C:\Users\mateu\Desktop\projekt infa\mingw64\bin\g++" -std=c++17 -c tydzien6.cpp -I"C:\Users\mateu\Desktop\projekt infa\SFML-3.1.0\include"
"C:\Users\mateu\Desktop\projekt infa\mingw64\bin\g++" tydzien6.o Game.o GameState.o Menu.o Stone.o -o sfml-app.exe -L"C:\Users\mateu\Desktop\projekt infa\SFML-3.1.0\lib" -lsfml-graphics -lsfml-window -lsfml-system -lgdi32
sfml-app.exe
pause