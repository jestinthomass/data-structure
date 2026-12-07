#include <stdio.h>
#include <stdlib.h>

// DFS, BFS and Topological Sort

#define SIZE 10

struct node       // to represent vertex and edge
{
    int data;
    int status;
    struct node *next, *point;
};

struct topsort    // to represent vertices of topological sort
{
    int n;
    struct topsort *next;
};

struct node *q[SIZE];     // to maintain queue

int front = 0, rear = 0;  // queue handling pointers

struct node *g = NULL;    // to store graph

struct topsort *tsort = NULL; // to store topological sort order


// Function declarations

void addvertex(int n);
struct node *find(int n);
void addedge(int u, int v);
void dfs(struct node *g1);
void dfs_visit(struct node *u);
void enqueue(struct node *s);
int emptyq(void);
struct node *dequeue(void);
void bfs(struct node *s);
void topsortout(void);
void printgraph(void);
void topsorting(int n);


// Function to add a vertex

void addvertex(int n)
{
    struct node *t = (struct node *)malloc(sizeof(struct node));

    t->data = n;
    t->status = 0;
    t->point = NULL;
    t->next = g;
    g = t;
}


// Function to find Vertex node address

struct node *find(int n)
{
    struct node *t = g;

    while (t != NULL && t->data != n)
        t = t->next;

    return t;
}


// Function to add an edge

void addedge(int u, int v)
{
    struct node *v1, *v2, *t;

    v1 = find(u);
    v2 = find(v);

    if (v1 == NULL || v2 == NULL)
        return;

    t = (struct node *)malloc(sizeof(struct node));

    t->next = v1->point;
    v1->point = t;
    t->point = v2;

    return;
}


// DFS search

void dfs(struct node *g1)
{
    struct node *t = g;

    while (t != NULL)
    {
        t->status = 0;   // Set as not visited
        t = t->next;
    }

    dfs_visit(g1);
}


// DFS visit

void dfs_visit(struct node *u)
{
    struct node *t, *t1;

    u->status = 1;       // Visit vertex

    printf("%d, ", u->data);

    t = u->point;

    while (t != NULL)
    {
        t1 = t->point;

        if (t1->status == 0)   // if not visited
            dfs_visit(t1);

        t = t->next;
    }

    topsorting(u->data);   // store the node in topological sort list
}


// enqueue operation

void enqueue(struct node *s)
{
    int r1 = rear;

    r1 = (r1 + 1) % SIZE;

    if (front == r1)
    {
        printf("Queue full\n");
        exit(1);
    }

    rear = r1;
    q[rear] = s;
}


// emptyq - to test queue is empty or not

int emptyq(void)
{
    if (front == rear)
        return 1;
    else
        return 0;
}


// dequeue operation

struct node *dequeue(void)
{
    if (emptyq())
    {
        printf("Empty queue\n");
        exit(2);
    }

    front = (front + 1) % SIZE;

    return q[front];
}


// BFS

void bfs(struct node *s)
{
    struct node *t = g, *t1, *u;

    while (t != NULL)
    {
        t->status = 0;   // Set all vertices as not visited
        t = t->next;
    }

    s->status = 1;       // Visit start vertex

    printf("%d, ", s->data);

    enqueue(s);

    while (!emptyq())
    {
        u = dequeue();

        t = u->point;

        while (t != NULL)
        {
            t1 = t->point;

            if (t1->status == 0)
            {
                printf("%d, ", t1->data);

                t1->status = 1;

                enqueue(t1);
            }

            t = t->next;
        }
    }
}


// Function to print a graph

void printgraph(void)
{
    struct node *t1, *t2, *t3;

    printf("\nVertex | Edge List\n");

    t1 = g;

    while (t1 != NULL)
    {
        printf("\n%d --->\t", t1->data);

        t2 = t1->point;

        while (t2 != NULL)
        {
            t3 = t2->point;

            printf("%d, ", t3->data);

            t2 = t2->next;
        }

        t1 = t1->next;
    }

    printf("\n");
}


// Inserting nodes in topological order list - at beginning

void topsorting(int n)
{
    struct topsort *z =
        (struct topsort *)malloc(sizeof(struct topsort));

    z->n = n;

    z->next = tsort;

    tsort = z;
}


// Printing topological order list

void topsortout(void)
{
    while (tsort != NULL)
    {
        printf("%d, ", tsort->n);

        tsort = tsort->next;
    }

    printf("\n");
}


// Main function to demonstrate graph, search and topological sort

int main()
{
    addvertex(1);
    addvertex(2);
    addvertex(3);
    addvertex(4);
    addvertex(5);

    addedge(1, 3);
    addedge(3, 1);
    addedge(1, 4);
    addedge(4, 1);
    addedge(2, 5);
    addedge(5, 2);
    addedge(2, 4);
    addedge(4, 2);
    addedge(5, 3);
    addedge(3, 5);
    

    printf("The graph is:\n");

    printgraph();

    printf("\nDFS traverse : ");
    dfs(find(1));

    // Reset queue pointers before BFS
    front = 0;
    rear = 0;

    printf("\nBFS traverse : ");
    bfs(find(1));

    printf("\nTopological sort order is : ");
    topsortout();

    return 0;
}
