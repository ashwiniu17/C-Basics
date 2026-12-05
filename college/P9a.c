//Infix to postix:

#include <stdio.h>
#include <string.h>
#include <ctype.h>
int top = -1;
char s[20];

int precedence(char ele)
{
    switch(ele)
    {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
        case '$':
            return 3;
        case '(':
            return 0;
    }
    return -1;
}

void push(char ele)
{
    s[++top] = ele;
}

char pop()
{
    return s[top--];
}

char associativity(char c)
{
    if(c == '^'|| c=='$')
        return 'R';
    return 'L';
}

int main()
{
    char infix[20], postfix[20], ch;
    int i, j = 0;

    printf("\nEnter the infix expression: ");
    scanf("%s", infix);

    printf("\nInfix expression: %s\n", infix);

    for(i = 0; i < strlen(infix); i++)
    {
        ch = infix[i];

        if(isalnum((unsigned char)ch))
        {
            postfix[j++] = ch;
        }

        else if(ch == '(')
        {
            push(ch);
        }

        else if(ch == ')')
        {
            while(top != -1 && s[top] != '(')
            {
                postfix[j++] = pop();
            }

            if(top != -1)
                pop();  // Discard '('
        }
        else
        {
            while(top != -1 &&
                 (precedence(s[top]) > precedence(ch) ||
                 (precedence(s[top]) == precedence(ch) &&
                 associativity(ch) == 'L')))
            {
                postfix[j++] = pop();
            }
            push(ch);
        }
    }
    while(top != -1)
    {
        postfix[j++] = pop();
    }
    postfix[j] = '\0';
    printf("\nPostfix expression: %s\n", postfix);
    return 0;
}
