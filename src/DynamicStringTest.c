#include <stdio.h>

#include "DynamicString.h"

int main(void)
{
    DynamicString* phrase = CreateDynamicString();
    int character;
    printf("Type any text. Press Enter to finish writing: \n");
    while ((character = getchar()) != '\n')
    {
        addItem(phrase, (char) character);
    };
    for (int i = 0; i < getSize(phrase); i++)
    {
        printf("%c", getItem(phrase, i));
    }
    // for (int i = 0; i < 50; i++)
    // {
    //     printf("%c", getItem(phrase, i));
    // }
    destruct(phrase);
    return 0;
}

