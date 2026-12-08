#include<stdio.h>
#include<stdlib.h>

struct node
{
    int data;
    struct node *next;
    struct node *rep;
};

struct node *head[20];
int count=0;

void makeset(int x)
{
    struct node *n=malloc(sizeof(struct node));
    n->data=x;
    n->next=NULL;
    n->rep=n;
    head[count++]=n;
    printf("set created successfully");
}

struct node *findset(int x)
{
    int i;
    struct node *t;

    for(i=0;i<count;i++)
    {
        t=head[i];
        if(t->data==x)
            return t->rep;
    }

    return NULL;
}

void unionset(int a,int b)
{
    struct node *s1,*s2,*t;

    s1=findset(a);
    s2=findset(b);

    if(s1==NULL||s2==NULL)
    {
        printf("element not found");
        return;
    }

    if(s1==s2)
    {
        printf("both belong to same set");
        return;
    }

    t=s2;

    while(t!=NULL)
    {
        t->rep=s1;
        t=t->next;
    }

    t=s1;

    while(t->next!=NULL)
        t=t->next;

    t->next=s2;
}

void display(int x)
{
    struct node *r,*t;
    r=findset(x);

    {
        printf("element not found");
        return;
    }

    printf("\nset members containing %d:",x);

    for(t=r;t!=NULL;t=t->next)
        printf("%d",t->data);
}

int main()
{
    int opt,a,b;

    do
    {
        printf("\n\n1.makeset");
        printf("\n2.findset");
        printf("\n3.unionset");
        printf("\n4.display");
        printf("\n5.exit");
        printf("\nenter your option:");
        scanf("%d",&opt);

        switch(opt)
        {
            case 1:
                printf("enter the data:");
                scanf("%d",&a);
                makeset(a);
                break;

            case 2:
                printf("enter set value:");
                scanf("%d",&a);

                if(findset(a)!=NULL)
                    printf("set found.representative=%d",findset(a)->data);
                else
                    printf("element not found");

                break;

            case 3:
                printf("enter first data:");
                scanf("%d",&a);
                printf("enter second data:");
                scanf("%d",&b);
                unionset(a,b);
                break;

            case 4:
                printf("enter the data:");
                scanf("%d",&a);
                display(a);
                break;

            case 5:
                printf("exiting..");
                break;

            default:
                printf("invalid option");
        }

    }while(opt!=5);

    return 0;
}

