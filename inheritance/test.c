#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int number;
    struct node *next;
} node;

int main(int argc, char *argv[])
{

    if (argc < 2)
    {
        printf("Program needs at least one argument to start");
        return 1;
    }

    node *list = NULL;

    for (int i = 1; i < argc; i++)
    {

        node *n = malloc(sizeof(node));
        if (n == NULL)
        {
            printf("Unsuccesful creation of new node\n");
            return 2;
        }
        n->number = atoi(argv[i]);
        n->next = list;

        list = n;
    }

    node *temp = list;
    while (temp != NULL)
    {
        printf("%d\n", temp->number);
        temp = temp->next;
    }
}
