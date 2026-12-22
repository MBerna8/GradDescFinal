## Progetto finale – Discesa del gradiente

Ricerca del minimo di una funzione matematica utilizzando l’algoritmo di discesa del gradiente

Input: 
- funzione qualsiasi continua come espressione testuale
- punto iniziale
- passo
- soglia sulla norma del gradiente
- numero massimo di aggiornamenti
- intervalli di visualizzazione per x e y (Dominio della funzione)


Lettura tramite *ExprTk* [https://github.com/ArashPartow/exprtk/]
Componenti:
- *exprtk::symbol_table<double>* - registro delle variabili indipendenti dell'espressione
- *exprtk::parser<double>* - parsing dell'espressione
- *exprtk::expression<double>* - contiene il meccanismo di calcolo della funzione


Da controllare
- Continuità?
- é espressione vailda
- passo è valido
- tolleraza è valida

Un passo non adatto o un gradiente piccolo o la non convessità non garantiscono il minimo globale.

Operazioni: approssimazione del gradiente ed esecuzione dell'algoritmo di discesa

Calcolo rapporto incrementale


Output: grafico della funzione con la traiettoria dei punti visitati

Visualizzazione di una superficie z=f(x,y) tramite *OpenGl* [https://registry.khronos.org/OpenGL-Refpages/gl2.1/]
Vista 3D preimpostata che renda leggibili la superficie e il percorso. Rotazione e zoom sono facoltativi


//
Organizzazione del progetto
Struttura delle cartelle:

gradient_descent/
├── CMakeLists.txt
├── README.txt
├── extern/include/exprtk.hpp
├── include/
│   ├── function.h
│   ├── optimizer.h
│   ├── input.h
│   └── viewer.h
├── src/
│   ├── main.cpp
│   ├── function.cpp
│   ├── optimizer.cpp
│   ├── input.cpp
│   └── viewer.cpp
└── examples/
    ├── esempio1/
    └── esempio2/


## Input

### Registrazione espressione
```
    typedef exprtk::symbol_table<double> symbol_table_t;
    typedef exprtk::expression<double>   expression_t;
    typedef exprtk::parser<double>       parser_t;
    typedef exprtk::parser_error::type error_t;

    double x = 0;
    double y = 0;

    symbol_table_t symbol_table;
    expression_t   expression;
    parser_t       parser;

    std::string expression_string = "x * y + 3";

    symbol_table.add_variable("x",x);
    symbol_table.add_variable("y",y);

    expression.register_symbol_table(symbol_table);
    parser.compile(expression_string,expression);

    x = 1.0;
    y = 2.0;
    expression.value(); // 1 * 2 + 3

    // 'x * -9 + 3' for x in range of [0,100) in steps of 0.0001
    for (x = 0.0; x < 100.0; x += 0.0001)
    {
        expression.value(); // x * -9 + 3
    }

    expression.release();
    symbol_table.clear();
```

### Controllo errori
[SECTION 21 - COMPILATION ERRORS]
```
    typedef exprtk::parser<T>          parser_t;
    typedef exprtk::parser_error::type error_t;

    if (!parser.compile(expression_string,expression))
    {
        for (std::size_t i = 0; i < parser.error_count(); ++i)
        {
            typedef exprtk::parser_error::type error_t;

            error_t error = parser.get_error(i);

            printf("Error[%02d] Position: %02d Type: [%14s] Msg: %s\n",
                    i,
                    error.token.position,
                    exprtk::parser_error::to_str(error.mode).c_str(),
                    error.diagnostic.c_str());
        }

        return false;
    }
```

### Per le derivate
[SECTION 23 - HELPERS & UTILS]



## Visualizzazione della superficie e della traiettoria
Dopo  aver  creato  la  finestra, il programma chiama *glfwMakeContextCurrent* per usare il contesto OpenGL associato
 