#include <iostream>
#include <algorithm>
using namespace std;
class product{
private:
	int id;
	string name;
	int manufacturerID;
	float price;
	int qualityRating;
public:
	
	void read(){
		cout<<"The name is "<< name<<endl;
		cout<<"The price is "<< price<<endl;
		cout<<"The product ID is "<<id<<endl;
		cout<<"The manufacturer ID is "<< manufacturerID<<endl;
		cout<<"The quality rating is "<< qualityRating<<endl;
	}
	
	void write(){
		cout<< "Enter the name of the product ";
		cin>>name;
		cout<< "Enter the price of the product ";
		cin>>price;
		cout<< "Enter the id of the product ";
		cin>>id;
		cout<< "Enter the manufacturer ID of the product ";
		cin>>manufacturerID;
		cout<< "Enter the quality rating of the product out of 5? ";
		cin>>qualityRating;
		
	}
	int giveID(){
		return id;
	}
	int giveprice(){
		return price;
	}
	int giverating(){
		return qualityRating;
	}
	~product(){
	}
	
};

class productList{
	private:
	product* plist;
	int size;
	public:
	
	productList(){
		cout<<"Size of Your List ";
		cin>>size;
		plist= new product[size];
		for(int i;i<size;i++){
			plist[i].write();
		}
	}
	
	void read(){
		for(int i=0;i<size;i++){
			plist[i].read();
			cout<<endl;
		}
	}
	
	void bubbleSort(){
		for(int i=0;i<size;i++){
			for(int j=i;j<size-1;j++){
				if(plist[j].giveID()>plist[j+1].giveID()){
					product temp=plist[j];
					plist[j]=plist[j+1];
					plist[j+1]=temp;
				}
			}		
		}
	}
	int min(int j){
		int temp=j;
		for(int i=temp+1;i<size;i++){
			if(plist[temp].giveprice()>plist[i].giveprice()){
				temp=i;
			}
		}
		return temp;
	} 
	
	void selectionSort(){
		for(int i=0;i<size;i++){
			int temp= min(i);
			product temp1=plist[i];
			plist[i]=plist[temp];
			plist[temp]=temp1;	
		}
	}
	void insertSort(){
		int sorted=0;
		int nonsorted=1;
		for(int i=nonsorted;i<size;i++){
			for(int j=sorted;j>=0;j--){
				if (plist[j].giverating()<plist[i].giverating()){
					product temp=plist[j];
					plist[j]=plist[i];
					plist[i]=temp;
					sorted++;
					nonsorted++;				
				}
				else{
					sorted++;
					nonsorted++;
				}
			}
		}
	}
	
};

int main(){
	productList list;
	list.bubbleSort();
	cout<<endl<<"For selection sort sorting by ID"<<endl;
	list.read();
	
	cout<<endl<<endl<<"now for selection sort sorting by price"<<endl;
	
	list.selectionSort();
	list.read();
	
	cout<<endl<<endl<<"now for insertion sort sorting by rating flipped"<<endl;
	list.insertSort();
	list.read();

	return 0;
}

