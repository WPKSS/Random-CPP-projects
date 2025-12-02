Hex
Klasyczny wariant gry Hex rozgrywany jest na heksagonalnej planszy o rozmiarach 11 x 11The classic variant of the game Hex is played on an 11 x 11 hexagonal board

Zasady gry są następujące

    Rozgrywka jest prowadzona przez dwóch graczy (czerwonego i niebieskiego).
    Rozpoczynającym jest gracz czerwony.
    Gracze wykonują kolejno ruchy polegające na postawieniu pionka swojego koloru na dowolnym, dotychczas nie zajętym polu.
    Ten z graczy, który połączy ciągłą linią dwa brzegi planszy własnego koloru wygrywa.

Więcej informacji na temat tej gry można znaleźć tutaj: https://en.wikipedia.org/wiki/Hex_(board_game)

Wejście/Input
Ciąg przypadków testowych, każdy z nich zaczyna się rysunkiem zawartości planszy oraz serią zapytań. Rozmiar planszy może wahać się od 1 do 11. Obecność pionka koloru czerwonego (gracz rozpoczynający) oznaczono literą: "r", a niebieskiego literą "b". Przykładowe plansze mogą wyglądać następująco:
------------------------------------------------------------------------------------------------------------------------
A sequence of test cases, each starting with a drawing of the board's contents followed by a series of queries. The size of the board can vary from 1 to 11. The presence of a red (starting player) pawn is denoted by the letter "r", and a blue pawn by the letter "b". Sample boards may look like this:

1.)  ---
    < r >
     ---
4.)           ---
           --<   >--
        --< b >-<   >--
     --< r >-<   >-<   >--
    < b >-< b >-<   >-< r >
     --<   >-< r >-< b >--
        --<   >-< r >--
           --<   >--
              ---
11.)                               ---
                                --<   >--
                             --<   >-< b >--
                          --<   >-<   >-<   >--
                       --<   >-<   >-<   >-<   >--
                    --<   >-<   >-<   >-< b >-< r >--
                 --<   >-<   >-<   >-<   >-<   >-< r >--
              --<   >-<   >-<   >-<   >-< r >-<   >-<   >--
           --< b >-< r >-< r >-<   >-<   >-< b >-<   >-< b >--
        --<   >-<   >-<   >-<   >-< r >-<   >-<   >-< b >-<   >--
     --<   >-< b >-< r >-< r >-< r >-< b >-<   >-<   >-<   >-< r >--
    < b >-<   >-<   >-<   >-<   >-<   >-< b >-<   >-<   >-<   >-< r >
     --< r >-<   >-< b >-< b >-< b >-<   >-<   >-<   >-< b >-< r >--
        --<   >-< r >-< r >-<   >-< b >-< r >-<   >-<   >-<   >--
           --< r >-< b >-<   >-< r >-<   >-<   >-<   >-<   >--
              --<   >-< r >-<   >-<   >-<   >-<   >-<   >--
                 --<   >-< r >-< b >-<   >-< r >-< b >--
                    --< r >-< r >-<   >-<   >-< r >--
                       --<   >-<   >-<   >-< b >--
                          --<   >-<   >-<   >--
                             --<   >-<   >--
                                --< b >--
                                   ---

Zapytanie może mieć następującą postać/A query can take the following form:

    (8 %) BOARD_SIZE - (przykładowe wejście/sample input - test 1)
    (8 %) PAWNS_NUMBER - (przykładowe wejście/sample input - test 2)
    (8 %) IS_BOARD_CORRECT - (przykładowe wejście/sample input - test 3)
    (20 %) IS_GAME_OVER - (przykładowe wejście/sample input - test 4)
    (20 %) IS_BOARD_POSSIBLE - (przykładowe wejście/sample input - test 5)
    (20 %) CAN_RED_WIN_IN_1_MOVE_WITH_NAIVE_OPPONENT
    CAN_BLUE_WIN_IN_1_MOVE_WITH_NAIVE_OPPONENT
    CAN_RED_WIN_IN_2_MOVES_WITH_NAIVE_OPPONENT
    CAN_BLUE_WIN_IN_2_MOVES_WITH_NAIVE_OPPONENT - (przykładowe wejście/sample input - test 6)
    (16 %) CAN_RED_WIN_IN_1_MOVE_WITH_PERFECT_OPPONENT
    CAN_BLUE_WIN_IN_1_MOVE_WITH_PERFECT_OPPONENT
    CAN_RED_WIN_IN_2_MOVES_WITH_PERFECT_OPPONENT
    CAN_BLUE_WIN_IN_2_MOVES_WITH_PERFECT_OPPONENT - (przykładowe wejście/sample input - test 7)

Wyjście/Output
Ciąg odpowiedzi, przynajmniej jedna na każdy przypadek testowy, rozdzielonych białym znakiem. Możliwe odpowiedzi dla każdego z przypadków testowych są następujące:

    BOARD_SIZE - liczba z przedziału <1;11> określająca rozmiar planszy. 
    PAWNS_NUMBER - liczba z przedziału <0;121> określająca liczbę pionów obydwu graczy znajdującą się na planszy. 
    IS_BOARD_CORRECT - odpowiedź w postaci YES/NO oznaczająca czy stan planszy jest poprawny, innymi słowy czy liczba pionów jednego z graczy jest odpowiednia w stosunku liczby pionów drugiego gracza. 
    IS_GAME_OVER - odpowiedź w postaci YES RED/YES BLUE/NO oznaczająca, czy (i jeśli tak, to który) z graczy zakończył rozgrywkę, czy połączył dwa należące do niego boki planszy nieprzerwaną ścieżką swojego koloru. 
    IS_BOARD_POSSIBLE odpowiedź w postaci YES/NO oznaczająca, czy stan planszy jest możliwy. Oznacza to, że plansza jest poprawna i że osiągnięcie takiego stanu nie oznaczało przeoczenia wcześniejszej wygranej jednego z graczy. 
    CAN_RED_WIN_IN_N_MOVE_WITH_NAIVE_OPPONENT (...) - odpowiedź w postaci YES/NO oznaczająca, czy jeden z graczy może w N (gdzie N należy do <1;2>) posunięciach zakończyć rozgrywkę grając z naiwnym przeciwnikiem (wykonującym najgorsze możliwe dla siebie posunięcia). Liczba posunięć N oznacza liczbę posunięć gracza, dla którego rozpatrujemy wygraną. Wygrana musi nastąpić w N-tym posunięciu co oznacza, że gracz musi mieć możliwość wykonania takiej liczby posunięć.
    Przykładowo, jeśli sprawdzamy czy gracz czerwony może wygrać w N = 2 posunięciach i aktualny ruch należy do gracza niebieskiego, to obydwaj gracze wykonają dwa posunięcia. W przypadku gdy aktualny ruch należy do gracza czerwonego to gracz czerwony wykona dwa posunięcia a niebieski tylko jedno.  
    CAN_RED_WIN_IN_N_MOVE_WITH_PERFECT_OPPONENT (...) - analogiczny przypadek do poprzedniego z tą różnicą, że gracz sprawdza czy może zakończyć rozgrywkę grając z doskonałym przeciwnikiem (wykonującym najlepsze możliwe dla siebie posunięcia) w N (gdzie N należy do <1;2>) posunięciach. 
