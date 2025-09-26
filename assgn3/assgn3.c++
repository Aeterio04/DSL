#include <iostream>
using namespace std;

class telephone_num{
	private:
	string name;
	int num;
	public:
	telephone_num(){}
	telephone_num(int inum,string iname){
		name=iname;
		num=inum;
	}
	void write(){
		cout<<"Enter Name:";
		cin>>name;
		cout<<"enter Number";
		cin>>num;
	}
	void read(){
		if(num==0){
		}
		else{
			cout<<"The name is "<<name<<" and the number is:"<<num<<endl;
		}
		
	}
	int givenum(){
		return num;
	}
	string givename(){
		return name;
	}
};
class telephone_book{
	private:
	telephone_num* tbook;
	
	int len;
	
	telephone_num* hashtable;
	public:
	telephone_book(){
	}
	void write(){
		cout<<"Input the number of numbers ";
		cin>>len;
		tbook=new telephone_num[len];
		hashtable=new telephone_num[len];
		telephone_num t1=telephone_num(0,"null");	
		hashtable=new telephone_num[len];
		for(int i=0;i<len;i++){
			hashtable[i]=t1;
		}
		
		for (int i=0;i<len;i++){
			tbook[i].write();
		}
	}
	void read(){
		for (int i=0;i<len;i++){
			tbook[i].read();
		}
	}
	void readhash(){
		for(int i=0;i<len;i++){
			cout<< i<<") ";
			hashtable[i].read();
		}
	}
	int hashfunc(string s){
		int sum=0;
		for(char a: s){
			sum+=int(a);
		}
		return sum % len;
	}
	
	int insert(int i,telephone_num t,int org){
		if(i==len){
			i=0;
		}
		if(hashtable[i].givenum()!=0){
			if(i+1==org){
					return 0;
				}
			insert(i+1,t,org);
		}
		else{
			hashtable[i]=t;
			return 1;
		}
		
	}
	void hasher(){
		for(int i=0;i<len;i++){
			int hashvalue=hashfunc(tbook[i].givename());
			insert(hashvalue,tbook[i],hashvalue);
		}
	}
	int search(int hashvalue,string s,int org){
		
		if(hashvalue==len){
			hashvalue=0;
		}
		
		if(hashtable[hashvalue].givename()==s){
			return hashtable[hashvalue].givenum();
		}
		else{	
			if(hashvalue+1==org){
				return 0;
			}
			else{
				search(hashvalue+1,s,org);
			}
			
		}
		return 0;
	}
	int deleteentry(int hashvalue,string s, int org){
		
		if(hashvalue==len){
			hashvalue=0;
		}
		
		if(hashtable[hashvalue].givename()==s){
			telephone_num t2=telephone_num(0,"null");
			hashtable[hashvalue]=t2;
			return 1;
		}
		else{	
			if(hashvalue+1==org){
				return 0;
			}
			else{
				search(hashvalue+1,s,org);
			}
			
		}
		return 0;
	}
};

int main(){
	int num,choice;
	int hashvalue;
	string name;
	telephone_book tbook;
	while(true){
		cout<<"What do u want to perform? \n 1. Insert \n 2. Search\n 3. Delete \n 4. Display Hashbook \n 5. Exit \n";
		cin>>choice;
		switch (choice){
			
			case 1:
				int ele;
				cout<<"Enter how many elements?: \n 1. Single value(Only after deletion) \n 2. Multiple Values\n";
				cin>>ele;
				if(ele-1){
					tbook.write();
					tbook.hasher();
					break;	
				}
				else{
					telephone_num temp;
					temp.write();
					hashvalue=tbook.hashfunc(temp.givename());
					int ins=tbook.insert(hashvalue,temp,hashvalue);
					if(ins){
						cout<<"element inserted"<<endl;
						break;
					}
					else{
						cout<<"failed to insert element"<<endl;
						break;
					}
				}
				
			case 2:
				cout<<"What is the name you want to search? "<<endl;
				cin>>name;
				hashvalue=tbook.hashfunc(name);
				
				num=tbook.search(hashvalue,name,hashvalue);
				if(num==0){
					cout<<"Person doesnt exist"<<endl;
					break;
				}
				cout<<"Phone number of "<<name<< " is "<<num<<endl;
				break;
				
			case 3:
				cout<<"What is the name you want to delete? "<<endl;
				cin>>name;
				hashvalue=tbook.hashfunc(name);
				
				num=tbook.deleteentry(hashvalue,name,hashvalue);
				if(num){
					cout<<"Element deleted successfully"<<endl<<"Current hashtable is :"<<endl;
					tbook.readhash();
					break;
				}
				else{
					cout<<"Element doesnt exist"<<endl;
					break;
				}
			
			case 4:
				tbook.readhash();
				break;
			
			case 5:
				return 0;
			
			default:
				cout<<"Please enter from the list \n";	
				break;	
		}
		
	}
	
}
