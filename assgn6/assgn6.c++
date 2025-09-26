#include <iostream>
using namespace std;

class seat{
	private:
	bool book_stat=0;
	int seatID;
	int userid;
	public:
	seat* next=NULL;
	seat* prev =NULL;
	void seatIDset(int seatnum){
		seatID=seatnum;
	}
	void display(){
		if (book_stat==0){
			cout<<"Seat ID= " <<seatID<<" and status is unbooked"<<endl;
		}
		else if (book_stat==1){
			cout<<"Seat ID= " <<seatID<<" and status is booked. User ID is "<<userid<<endl;
		}
	}
	void book(int id){
		cout<<"seat booked for "<<id<<" user"<<endl;
		book_stat=1;
	}
	char istaken(){
		if (book_stat==0){
			return 'o';
		}
		else{
			return 'x';
		}
	}
};

class user{
	private:
	int userID;
	public:
	user(int id){
		userID=id;
	}
	
};

class theatre{
	private:
	seat **columns;
	int c,r;
	int seatnum;
	public:
	theatre(){
		cout<<"what are the number of columns "<<endl;
		cin>>c;
		cout<<"what are the number of rows"<<endl;
		cin>>r;
		columns=new seat*[c];
		seatnum=1;
		for (int i=0;i<c;i++){
			columns[i]=NULL;
			for(int j=0;j<r;j++){
				seat* temp= new seat();
				temp->seatIDset(seatnum);
				seatnum++;	
				if(columns[i]==NULL){
					columns[i]=temp;
					temp->next=temp;
				}
				else{
					seat *nptr=columns[i]->next;
					while(nptr->next!=columns[i]->next){
						nptr=nptr->next;
					}
					nptr->next=temp;
					temp->prev=nptr;
					nptr->next=columns[i];
				}
			}
		}
	}
	void display(){
		for(int i=0;i<c;i++){
			
			seat* temphead=columns[i];
			seat* temp=temphead;
			for(int j=0;j<r;j++){
				char val=temp->istaken();
				cout<< val <<" ";
				temp=temp->next;
			}
			cout<<endl;
		}
	}
	void book(int R,int C,int id){
		
			
			seat* temphead=columns[C-1];
			seat* temp=temphead;
			for(int j=0;j<R;j++){
				temp=temp->next;
			}
			
	}
		
};

int main(){
	theatre t1;
	t1.display();
	t1.book(1,1,1);
	cout<<"now"<<endl;
	t1.display();
}
