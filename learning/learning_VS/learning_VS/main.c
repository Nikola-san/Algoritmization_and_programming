#include <limits.h>
#include <stddef.h> // здесь определён тип `size_t`
#include <stdio.h>

int a = 100; // глобальная переменная

int main()
{
    /*
    1. Типы переменных.
    Переменная `sum` имеет тип `char`, поэтому результат сложения
    не помещается и хранится вовсе не 190.
    На что можно изменить тип переменной `sum`, чтобы там хранилось число 190? short / unsigned char
    Что означают строки 20 и 21? строка 20 задаёт значение переменной maxValue максимальное возможное значение для типа char. В строке 21 переменной charSize типа size_t присваивается значение размера типа char.
    */

    unsigned char myChar = 130;
    char anotherChar = 60;
    unsigned char sum = myChar + anotherChar;

    char maxValue = CHAR_MAX;
    size_t charSize = sizeof(char);
    {
        int x = 5;
        int y = 10.5;

        double z = x / y; // z = ?

        x++;
    }
    // printf("maxValue = %d\n", maxValue);
    // printf("charSize = %zu\n", charSize);


    // 2. Циклы. Перепишите логику цикла while через цикл for.

    int i = 1, j = 2, a = 3;
    while (i < 10 || j < 10)
    {
        a -= i * j;
        i += j;
        j += i;
    }

    {
        int i = 1, j = 2, a = 3;

        for (; i < 10 || j < 10;)
        {
            a -= i * j;
            i += j;
            j += i;
        }
    }

    {
        int i = 100;
        int a = 25;
        while (i > 10)
        {
            a += i;
            i -= 5;
        }
    }

    {
        int a = 25;
        for (int i = 100; i > 10; i -= 5) {
            a += i;
        }
    }

    // 3. Области видимости
    // Какое значение будет иметь переменная `a`
    // сразу после выхода из локальной области видимости?
    // Как можно изменить код, чтобы после выхода из области видимости
    // значение i не было потеряно и было прибавлено к `a`?

    a = 200;
    a++; // 201
    i = 5;
    { // локальная область видимости
        int a = 300;
        int i = 5;
        {
            a++; // 301
            double a = 4.5;
            a += 10; // 14.5
        }
        a++; // 302
    }
    a += i; // как сделать так, чтобы после этой строки `a` возросло на i=5?

    /* 4. Спецификатор класса памяти `static`.
    Чему будет равна переменная redCount после исполнения цикла?
    redCount = 3.
    А если убрать ключевое слово `static` у переменной `staticColor`?
    redCount = 5 (на каждой итерации staticColor заново
    инициализируется значением 'r', поэтому выполняется первый if).
    */

    short redCount = 0;
    for (int i = 0; i < 5; i++)
    {
        static char staticColor = 'r'; // red
        if (staticColor == 'r')
        {
            redCount++;
            staticColor = 'b'; // blue
        }
        else if (staticColor == 'b')
        {
            staticColor = 'r';
        }
    }

    /* 5. Перечисления (enum)
     * 5a. Добавьте ещё 2-3 цвета в `enum eColor`
     * 5б. Реализуйте следующую логику:
     * переменная `color` содержит цвет BLUE, если переменная `a`
     * чётная, иначе цвет RED.
     */

    enum eColor // объявление типа
    {
        BLACK, // 0
        BLUE, // 1
        RED = 5, // 5
        ORANGE, // 6
        LIME, // 7
        PURPLE, // 8
    };

    enum eColor color;
    // напишите здесь свой код
    {
        char a = 3;
        if (a % 2 == 0) {
            color = BLUE;
        }
        else {
            color = RED;
        }
    }

    {
        enum eCar
        {
            Volvo,
            Chery,
            Volga,
        };
        enum eCar Car = Volvo;
        Car = RED;
        Car = Volga;

        int a;
        switch (Car) {
        case Volga:
            a = 2;
            break;
        default:
            a = 0;
        }
    }
    // char a = 3;
    // enum eColor color = (a % 2 == 0) ? BLUE : RED;

    // 6. Оператор switch
    // Напишите фрагмент кода, который реализует с помощью switch
    // следующую логику: в переменной ch дано значение символа
    // - Если символ 'y' (т.е. yes) в любом регистре, то присвоить
    // переменной `у` значение переменной `x`
    // - Если символ 'n' (т.е. no) в любом регистре, то присвоить
    // переменной `у` значение (x * 2)
    // - Если любой другой симол, то присвоить значение 0

    char ch = 'Y', x = 5, y;
    switch (ch) {
    case 'Y': case 'y': y = x; break;
    case 'N': case 'n': y = x * 2; break;
    default: y = 0;
    }

    return 0;
}
