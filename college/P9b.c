// Infix to Prefix

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 20

int top = -1;
char s[MAX_SIZE];
char infix[MAX_SIZE], prefix[MAX_SIZE], ch;

char associativity(char c)
{
    if (c == '^' || c == '$')
        return 'R';

    return 'L'; // Default to left-associative
}

int precedence(char ele)
{
    switch (ele)
    {
        case '+':
        case '-':
            return 1;

        case '*':
        case '/':
            return 2;

        case '^':
        case '$':
            return 3; // Higher precedence for right-associative '^'

        case '(':
        case ')':
            return 0;
    }
}

void push(char ele)
{
    s[++top] = ele;
}

char pop()
{
    return s[top--];
}

void reverseString(char str[])
{
    int length = strlen(str);
    int i, j;
    char temp;

    for (i = 0, j = length - 1; i < j; i++, j--)
    {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void infixToPrefix(char infix[], char prefix[])
{
    int j = 0;

    for (int i = 0; i < strlen(infix); i++)
    {
        char ch = infix[i];

        if (isalnum(ch))
        {
            prefix[j++] = ch;
        }
        else if (ch == ')')
        {
            push(ch);
        }
        else if (ch == '(')
        {
            while (s[top] != ')')
            {
                prefix[j++] = pop();
            }

            pop(); // Discard ')'
        }
        else
        {
            while (precedence(s[top]) > precedence(ch) ||
                   (precedence(s[top]) == precedence(ch) &&
                    associativity(ch) == 'R'))
            {
                prefix[j++] = pop();
            }

            push(ch);
        }
    }

    while (top != -1)
    {
        prefix[j++] = pop();
    }

    prefix[j] = '\0';

    reverseString(prefix);
}

int main()
{
    printf("\nEnter the infix expression: ");
    scanf("%s", infix);

    reverseString(infix);

    printf("\nReversed Infix expression: %s\n", infix);

    infixToPrefix(infix, prefix);

    printf("\nPrefix expression: %s\n", prefix);

    return 0;
}