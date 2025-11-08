#include <iostream> 
using namespace std;

class taskmanger
{
struct Node{
    string data;
    Node *next;
    bool statu;
    int priority;
};
Node *head;
Node *tail;
int length;
public:
taskmanger()
{
    head=tail=nullptr;
    length=0;
}
~taskmanger()
{
    Node *curr=head;
    while(curr!=nullptr)
    {
        Node *temp=curr;
        curr=curr->next;
        delete temp;
    }
   head=tail=nullptr;
   length=0;
}

void addtask(string x, bool y, int z)
{

    Node *New=new Node;
    New->data=x;
    New->statu=y;
    New->priority=z;
    New->next=nullptr;
    if(isempty())
    {
        head=tail=New;
    }
    else{
        tail->next=New;
        tail=New;
    }
    length++;
}

bool isempty()
{
return length==0;
}

void viewtasks()
{
    if(isempty())
    {
        cout <<"the list is empty\n";
    }
    else
    {
        Node*temp=head;
    while(temp!=nullptr)
    {
        if(temp->statu)
        {
            cout<<" the task is "<<temp->data<<"\n its statu is completed[T]"<<"\n its priority is "<<temp->priority<<"\n";
            temp=temp->next;
        }
        else
        {
        cout<<" the task is "<<temp->data<<"\n its statu is NOT completed[F]"<<"\n its priority is "<<temp->priority<<"\n";
        temp=temp->next;
        }
    }
    }

    
}

void update(int p)
{
    
    if(p<=0||p>length)
    {
        cout <<"the task is not exist!\n";
    }
    else
    {
        Node *temp=head;
        for(int i=1;i<p;i++)
        {
             temp=temp->next;
        }
        if(temp->statu==0)
        {
           temp->statu=1;
           cout<<"!! the task is updated !!\n";

        }
        else{
            cout <<"the task is already completed!\n";
        }
        
    }
}

void sort()
{
    
    for(int i=0;i<length-1;i++)
    {
            Node *temp=head;
        while(temp->next!=nullptr)
        {
            if(temp->priority < temp->next->priority)
            {
              int x=temp->priority;
                temp->priority = temp->next->priority;
                temp->next->priority = x;

                string y=temp->data;
                temp->data = temp->next->data;
                temp->next->data= y;

                bool z=temp->statu;
                temp->statu = temp->next->statu;
                temp->next->statu = z;
            }
            temp=temp->next;
            
        }
    }
    cout <<"!! the tasks are sorted !!\n";
}

void removefirst()
{
    if(length==0)
    {
        cout <<"under flowed\n";
    }
    else if(length==1)
    {
        delete head;
        head=tail=nullptr;
    }
    else{
        Node *temp=head;
        head=head->next;
        delete temp;
    }
    length--;
}

void removetask(string x)
{
    if (isempty())
    {
        cout <<"the list is empty\n";
    }
    else{
        if(!exist(x))
    {
        cout <<"the task is not exist \n";
        return;
    }
     if(head->data==x)
    {
        removefirst();
        return;
    }
    
        Node*temp=head;
        while(temp->next!=nullptr&&temp->next->data!=x)
        {
            temp=temp->next;
        }
        if(temp->next!=nullptr)
        {
        Node *del=temp->next;
        temp->next=del->next;
        delete del;
        length--;
        }
    }
    
}

bool exist(string x)
{
Node *temp=head;
int pos=1;
while(temp!=nullptr)
{
if(temp->data==x)
{
    cout <<"the task is number "<<pos<<"\n";
    return true;
}
temp=temp->next;
pos++;

}
return false;
}

};

int main()
{
taskmanger t;
int op,n,pr;
bool st;
string task,del;

cout <<"HI, I'm here to help you to manage your day\n";

while(true)
{

    cout<<"===============AMR===============\n";
   
   cout <<"please chose the operation you want to do\n";
   cout<<"1.Add new task\n";
   cout<<"2.View all tasks\n";
   cout<<"3.Mark a task as complete\n";
   cout<<"4.sort the tasks\n";
   cout<<"5.delete a task\n";
   cout<<"6.Exit\n";

    cout <<"please enter the number of operation\n" ;
    cin>>op;
    cout<<"===============AMR===============\n";
    switch(op)
     {
          case 1:
          cout <<"enter the task\n";
          cin>>task;
          cout <<"enter the statu of task(0->F | 1->T)\n";
          cin>>st;
          cout <<"enter the priority of task\n";
          cin>>pr;
          t.addtask(task,st,pr);
          break;
          case 2:
          t.viewtasks();
          break;
          case 3:
          if(t.isempty())
         {
         cout <<"the list is empty\n";
         }
         else
         {
         cout <<"enter the number of the task to update\n";
         cin>>n;
         t.update(n);
         }
         break;
         case 4:
         if(t.isempty())
         {
         cout <<"the list is empty\n";
         }
         else
         {
         t.sort();
         }
         break;
         case 5:
         if(t.isempty())
         {
         cout <<"the list is empty\n";
         }
         else
         {
         cout <<"please enter the task to delete \n";
         cin>>del;
        t.removetask(del);
         }
        
         break;
         case 6:
         cout <<"Bye!\n";
         return 0;
         default :
         cout<<"Wrong Operation!!\n";
     }
}
    return 0;
}