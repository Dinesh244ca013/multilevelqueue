#include<iostream>
#include<queue>
using namespace std;

int main()
{
   int n;
   cout<<"enter number of process\n";
   cin>>n;

   string pid[n];
   int at[n],bt[n],priority[n],tat[n],wt[n],rt[n];

   cout<<"enter process, Arrival time, burst_time, priority\n";
   for(int i=0;i<n;i++)
   {
       cin>>pid[i]>>at[i]>>bt[i]>>priority[i];
       rt[i]=bt[i];
   }

   queue<int>q1;
   queue<int>q2;

   for(int i=0;i<n;i++)
   {
      if(priority[i]==1)
      {
          q1.push(i);
      }else{
        q2.push(i);
      }
   }

   // calculate round robin
   int time =0;
   int qt=3;
   string gant=" ";
   while(!q1.empty())
   {
      int i=q1.front();
      q1.pop();
      gant=gant+pid[i]+" ";

      if(rt[i]>qt)
      {
          time=time+qt;
          rt[i]=rt[i]-qt;
          q1.push(i);
      }
      else{

        time=time+rt[i];
        rt[i]=0;
        tat[i]=time-at[i];
        wt[i]=tat[i]-bt[i];
      }
   }

   while(!q2.empty())
   {
       int i=q2.front();
       q2.pop();

       if(time<at[i])
           time=at[i];

       gant+=pid[i]+" ";
       time=time+bt[i];
       tat[i]=time-at[i];
       wt[i]=tat[i]-bt[i];
   }

   float atat=0,awt=0;
   cout<<"Gantt chart of process"<<" "<<gant<<endl;

   cout<<"process\tArrival\tBurst\tPriority\tTurnAround\twaiting\n";
   for(int i=0;i<n;i++)
   {
       cout<<pid[i]<<"\t"<<at[i]<<"\t"<<bt[i]<<"\t"<<priority[i]<<"\t\t"<<tat[i]<<"\t\t"<<wt[i]<<endl;
       atat=atat+tat[i];
       awt=awt+wt[i];
   }
   cout<<"Average turnaround time is"<<atat/n<<endl;
   cout<<"Average Waiting time is "<<awt/n<<endl;
}
