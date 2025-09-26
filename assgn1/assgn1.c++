#include <iostream>
#include <algorithm>
using namespace std;
class shopper{
private:
	int id;
	string name;
	float price;
public:
	shopper(string INPname, int INPid,int INPprice){
		name=INPname;
		id=INPid;
		price=INPprice;
	}
	shopper(){
		cout<<"";
	}
	void read(){
		cout<<"The name is "<< name<<endl;
		cout<<"The price is "<< price<<endl;
	}
	
	void write(){
		cout<< "Enter the name of the product ";
		cin>>name;
		cout<< "Enter the price of the product ";
		cin>>price;
		cout<< "Enter the id of the product ";
		cin>>id;		
	}
	float giveprice(){
		return price;
	}
	
};

int searchSequential(shopper*  arr,int len,float price){
	for(int i;i<len;i++){
		if (arr[i].giveprice()==price){
			arr[i].read();
			return 1;
		}
	}
	return 0;
}
int searchSentinel(shopper* arr,int len, float price){
	shopper templast("temp",0,0);
	arr[len-1]=templast;
	for(int i;i<len;i++){
		if(arr[i].giveprice()==0){
			return 0;
		}
		else if (arr[i].giveprice()==price){
			arr[i].read();
			return 1;
		}
	}
}

int main(){
	shopper shoppees[3];
	for (int i=0;i<3;i++){
		shoppees[i].write();
	}
	float price;
	cout<< "What price do you want to search? ";
	cin>>price;
	if(searchSequential(shoppees,3,price)){
		cout<<"found sequential \n";
	}
	else{
		cout<<"notfound \n";
	}
	if(searchSentinel(shoppees,3,price)){
		cout<<"found sentinel";
	}
	else{
		cout<<"notfound";
	}
}
