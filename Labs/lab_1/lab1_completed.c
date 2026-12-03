#include <limits.h>
#include <stddef.h> // здесь определён тип `size_t`

int a = 100; // глобальная переменная

int main(void)
{
    /* 1. Типы переменных. */
    {
        /*
         1. Типы переменных.
         Переменная `sum` имеет тип `char`, поэтому результат сложения 
         не помещается и хранится вовсе не 200. 
         На что можно изменить тип переменной `sum`, чтобы там хранилось число 200?  
         Что означают строки 20 и 21?
         */
        unsigned char myChar = 130;
        unsigned char anotherChar = 60;
        int sum = myChar + anotherChar; // 190

        /* CHAR_MAX — максимальное значение типа char.
          sizeof(char) — размер char в байтах; по стандарту C он всегда равен 1.
         */
        char maxValue = CHAR_MAX;
        size_t charSize = sizeof(char);

        (void)sum;
        (void)maxValue;
        (void)charSize;
    }

    /* 2. Циклы. Эквивалент исходного while через for. */
    {
        int i = 1, j = 2, localA = 3;

        for (; i < 10 || j < 10; )
        {
            localA -= i * j;
            i += j;
            j += i;
        }

        (void)localA;
    }

    /* 3. Области видимости. */
    {
        int localA = 200;
        int i; // объявляем во внешней области, чтобы значение не потерялось

        localA++; // localA == 201

        {
            int localA = 300; // скрывает внешнюю localA только внутри блока
            localA++;         // эта localA становится 301
            i = 5;
        }

        /* После выхода из внутреннего блока внешняя localA всё ещё равна 201. */
        localA += i; // теперь localA == 206

        (void)localA;
    }

    /* 4. static. */
    {
        short redCount = 0;

        for (int i = 0; i < 5; i++)
        {
            static char staticColor = 'r';

            if (staticColor == 'r')
            {
                redCount++;
                staticColor = 'b';
            }
            else if (staticColor == 'b')
            {
                staticColor = 'r';
            }
        }

        /* Со static: redCount == 3.
         * Без static переменная создавалась бы заново как 'r' на каждой итерации,
         * поэтому redCount был бы равен 5.
         */
        (void)redCount;
    }

    /* 5. Перечисления (enum). */
    {
        enum eColor
        {
            BLACK,
            BLUE,
            GREEN,
            YELLOW,
            WHITE,
            RED = 5
        };

        int localA = 200;
        enum eColor color;

        if (localA % 2 == 0)
            color = BLUE;
        else
            color = RED;

        (void)color;
    }

    /* 6. Оператор switch. */
    {
        char ch = 'Y', x = 5, y;

        switch (ch)
        {
            case 'y':
            case 'Y':
                y = x;
                break;

            case 'n':
            case 'N':
                y = x * 2;
                break;

            default:
                y = 0;
                break;
        }

        (void)y;
    }

    return 0;
}
