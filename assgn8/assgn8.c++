#include <iostream>
using namespace std;


class order{
	int item;
	int price;
	public:
	static int orderno;
	
	order(){
		item=-1;
		orderno++;
	}
	order(int i,int p){
		item=i;
		price=p;
		orderno++;
	}
	bool exist(){
		if(item){
			return true;
		}
		else{
			return false;
		}
	}
	int giveid(){
		return orderno;
	}
	int giveitem(){
		return item;
	}
	int giveprice(){
		return price;
	}
	void display(){
		cout<<"item id is: "<<item<<" price is: "<<price<<endl;
	}

};
int order::orderno=0;
class queue{
	
	int start=0;
	int end=-1;
	int choice;
	order* q= new order[300];
	public:
	
	int ordermenu(){
		int temp1,temp2;
		cout<<"what is ur item no.? ";
		cin>>temp1;
		cout<<"what is the price: ";
		cin>>temp2;
		cout<<"is ur order priority? 1 for yes 0 for no";
		cin>>choice;
		order temp(temp1,temp2);
		if(choice){
			int a= pushpriority(temp);
			return a;
		}
		else{
			int a=push(temp);
			return a;
		}
		
	}

	int push(order a){
		if (end==299 && start==0 ){
			cout<<"queue full";
			return end;
		}
		else if(end==299){
			end=-1;
		}
		q[end+1]=a;	
		end++;
		return a.giveid();
		}
	int pushpriority(order a){
		for (int i=end+1;i>start;i--){
			q[i]=q[i-1];
		}
		q[start]=a;
		end++;
		return a.giveid();
	}
	order pop(){
		if(end!=-1){
			order temp;
			temp=q[start];
			start++;
			return temp;
		}
		else{
			cout<<"Empty queue";
		}
	}
	order pop(int n){
		int s;
		for(int i=start;i<=end;i++){
			if(n==q[i].giveid()){
				s=n;
				break;	
			}
		}
		
		if (q[s].exist()){
			order temp;
			temp=q[s];
			for(int i=s;i>=start;i--){
				q[i]=q[i-1];
			}
			start++;
			return temp;
		}
		else{
			cout << "doesnt exist"<<endl;
		}
	}
	void display(){
		for(int i=start;i<=end;i++){
			q[i].display();
		}
	}

};

class sys{
	queue q;
	int temp;
	public:
	
	void run(){
		int inp;
		while(inp!=4){
			cout<<"<------Welcome To Joe's Pizza------>";
			cout<<"\n Enter your choice:\n 1. Order\n 2. Cancel Order\n 3. Order Completed\n 4.Exit\n";
			cin>>inp;
			
			switch (inp){
				
				case 1:
					temp=q.ordermenu();
					cout<<"Your order no. is "<<temp<<endl;
					displayadmin();
					break;
				case 2:
					cout<<"Enter the order no. You want to cancel"<<endl;
					cin>>temp;
					q.pop(temp);
					displayadmin();
					break;
				case 3:
					q.pop();
					displayadmin();
					break;
			}
		}
	}

	void displayadmin(){
		cout<<"The queue rn is:\n";
		q.display();
		cout<<endl;
	}
};

int main() {
	sys s1;
	s1.run();
}

