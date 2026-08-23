#include<stdio.h>
#include<string.h>
#include<stdlib.h>
static int i=1;
struct st{
	int roll;
	char name[20];
	float marks;
	struct st *next;
};
void stud_add(struct st **);
void stud_show(struct st *);
void stud_mod(struct st *);
void stud_del(struct st **);
void stud_sav(struct st **);
int count(struct st *);
int rollno(struct st *);
void main()
{
	struct st *head=0;
	int op,i;
	while(1){
                printf("\n");
                printf("	STUDENT RECORD MENU\n");
                printf("	-------------------\n");
		printf("	1)Add new record\n	2)Show the student data\n	3)Modify a record\n	4)Delete a record\n	5)save/sorting/delete all/reverse\n\n");
                printf("ENTER THE OPTION TO SELECT\n");
		scanf("%d",&op);
		switch(op)
		{
			case 1:stud_add(&head);break;
			case 2:stud_show(head);break;
			case 3:stud_mod(head);break;
			case 4:stud_del(&head);break;
			case 5:stud_sav(&head);break;
		}
	}
}
void stud_add(struct st **p)
{
	struct st *new=malloc(sizeof(struct st));
	struct st *pos;
	printf("Enter name and percentage\n");
	new->roll=rollno(*p);
	scanf("%s %f",new->name,&new->marks);
	if(*p==0||new->roll<(*p)->roll)
	{
		new->next=*p;
		*p=new;
	}
	else
	{
		pos=*p;
		while((pos->next!=0)&&(new->roll>pos->next->roll))
			pos=pos->next;
		new->next=pos->next;
		pos->next=new;
	}
}
void stud_show(struct st *p)
{
	while(p)
	{
		printf("%d %s %f\n",p->roll,p->name,p->marks);
		p=p->next;
	}
}
void stud_mod(struct st *p)
{
	char op;
         if(p==0){
                 printf("No records found\n");
                 return;
         }
         printf("r:to search rollno\n");
         printf("n:to search name\n");
         printf("p:percentage based\n");
         printf("Enter choice:\n");
         scanf(" %c",&op);
         if(op=='r'){
                 int num;
                 printf("Enter rollno to search:\n");
                 scanf("%d",&num);
                 while(p){
                         if(num==p->roll){
                                 printf("%d %s %f\n",p->roll,p->name,p->marks);
                         }
                         p=p->next;
                 }
         }
         else if(op=='n'){
                 char n[20];
                 printf("Enter name to search:\n");
                 scanf(" %s",n);
                 while(p){
                         if(strcmp(n,p->name)==0){
                                 printf("%d %s %f\n",p->roll,p->name,p->marks);
                         }
                         p=p->next;
                 }
         }
         else if(op=='p'){
                 int num;
                 printf("Enter percentage to search:\n");
                 scanf("%d",&num);
                 while(p){
                         if(num==p->marks){
                                 printf("%d %s %f\n",p->roll,p->name,p->marks);
                         }
                         p=p->next;
                 }
         }
}
	/*
	int op;
	printf("enter which record to search for modification\n1)roll\n2)naame\n3)marks\n");
	scanf("%d",&op);*/
void stud_del(struct st **p)
{
	struct st *del=*p,*prev;
	int op,r;
	char s[10];
	printf("select option to delete on what bases\n1)enter a roll to del\n2)enter a name to del\n");
	scanf("%d",&op);
	printf("enter data\n");
	if(op==1)
		scanf("%d",&r);
	else if(op==2)
		scanf("%s",s);
	if(op==1)
	{
		while(del->roll!=r)
		{
			prev=del;
			del=del->next;
		}
		prev->next=del->next;
		free(del);
	}
	else if(op==2)
	{
		while(strcmp(s,del->name)!=0)
		{
			prev=del;
			del=del->next;
		}
		prev->next=del->next;
		free(del);
	}
	else 
		printf("choose correct option\n");
}
void stud_sav(struct st **p)
{
	char op2,op4,op3;
          printf("E:save_and exit or exit_without_saving\n");
          printf("t:sort_with_name or sort_with_percentage\n");
          printf("l:deleteAll the nodes\n");
          printf("r:reverse the list\n");
          printf("Enter choice:\n");
          scanf(" %c",&op2);
          if(op2=='E'){
                  printf("s:save and exit\n");
                  printf("e:exit without saving\n");
                  printf("Enter choice:\n");
                  scanf(" %c",&op4);
                 if(op4=='e')
                         exit(0);
                 else if(op4=='s'){
                         if(*p==0){
                                 printf("No records found\n");
                                 return;
                         }
                         struct st *q=*p;
                         FILE *fp;
                         fp=fopen("student_data","w");
                         while(q){
                                 fprintf(fp,"%d %s %f\n",q->roll,q->name,q->marks);
                                 q=q->next;
                         }
                         exit(0);
                 }
         }
         else if(op2=='t'){
                 printf("Enter:\n");
                 printf("n:sort with name\n");
                 printf("p:sort with percentage\n");
                 scanf(" %c",&op3);
                 if(op3=='n'){
                         struct st *p1=*p,*p2,t;
                         int i,j,c_n=count(p1);
                         for(i=0;i<c_n-1;i++){
                                 p2=p1->next;
                                 for(j=0;j<c_n-1-i;j++){
                                         if(strcmp(p1->name,p2->name)>0){

                                                 t.roll=p1->roll;
 						    p1->roll=p2->roll;
                                                 p2->roll=t.roll;

                                                 strcpy(t.name,p1->name);
                                                 strcpy(p1->name,p2->name);
                                                 strcpy(p2->name,t.name);

                                                 t.marks=p1->marks;
                                                 p1->marks=p2->marks;
                                                 p2->marks=t.marks;
                                         }
                                         p2=p2->next;
                                 }
                                 p1=p1->next;
                         }
                 }
                 else if(op3=='p'){
                         struct st *p1=*p,*p2,t;
                         int i,j,c_n=count(p1);
                         for(i=0;i<c_n-1;i++){
                                 p2=p1->next;
                                 for(j=0;j<c_n-1-i;j++){
                                         if(p1->marks>p2->marks){

                                                 t.roll=p1->roll;
                                                 p1->roll=p2->roll;
                                                 p2->roll=t.roll;

                                                 strcpy(t.name,p1->name);
                                                 strcpy(p1->name,p2->name);
                                                 strcpy(p2->name,t.name);

                                                 t.marks=p1->marks;
                                                 p1->marks=p2->marks;
                                                 p2->marks=t.marks;
                                         }
                                         p2=p2->next;
                                 }
                                 p1=p1->next;
                         }
                 }
                 }
                 else if(op2=='l'){
			 struct st *del=*p;
                         int c=1;
                         while(del){
                                 *p=del->next;
                                 free(del);
                                 printf("deleted node:%d\n",c++);
                                 del=*p;
                         }
                         printf("All NODES DELETED\n");
                 }
         else if(op2=='r'){
                 struct st *t,*q1=*p;
                 int c=count(q1);
                 int i,j;
                 for(i=0;i<c;i++)
                 {
                         t=q1;
                         for(j=0;j<c-1-i;j++)
                                 t=t->next;
                                 printf("%d %s %f\n",t->roll,t->name,t->marks);
                 }
         }
}
int count(struct st *ptr){
	int c=0;
	while(ptr){
		c++;
		ptr=ptr->next;
	}
	return c;
}
int rollno(struct st *p)
{
	int c=1;
	struct st *t;
	while(1)
	{
		t=p;
		while(t)
		{
			if(t->roll==c)
				break;
			t=t->next;
		}
		if(t==0)
			return c;
		c++;
	}
}
