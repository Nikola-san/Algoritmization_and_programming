/* Практика 2.
- Области видимости
- Условия, циклы
- перечисления
- дебаггер */

int a = 42; // глобальная переменная

int main()
{
    float f = 0.2, g = 0.1;
    float h = f + g;

    // namespaces (области видимости)

    int a = 5;
    {
        int a = 2; // локальная переменная в области видимости
        int b = a;
        {
            int b = 0;
        }
        b++;
    }

    // условия, циклы, switch/case

    int flag = 1;

    if (flag > 100)
    { // к слову, в однострочных if'ах скобки можно не писать
        a = 20;
    }
    else
    {
        a = 15;
    }

    for (int i = 0; i < 10; i++)
    {
        a += 2;
    }

    int iWhile = 5;
    while (iWhile > -100)
    {
        iWhile -= 120;
    }

    char c = 'y';
    int result = 5;
    switch (c)
    {
    case 'a':
        result = 100;
        break;
    case 'b':
        break;
    case 'd':
        result = 10;
        break;
    default:
        result = -1;
    }

    // перечисления (enum)
    enum carType 
    {
        HONDA,
        VOLVO,
        FORD,
        RENAULT,
    };
    
    enum carType myCar = FORD;

    int renaultCounter = 0;

    if(myCar == RENAULT)
        renaultCounter++;

    return 0;
}