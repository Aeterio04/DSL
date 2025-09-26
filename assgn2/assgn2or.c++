#include <iostream>
using namespace std;

class employee{
	private:
	string empName;
	int joinYear;
	public:
	
	void read(){
		cout<<"The name of the Employee is "<<empName<<" and year of joining is "<<joinYear<<endl;
	}
	void write(){
		cout<<"Enter the name of the employee: ";
		cin>>empName;
		cout<<"Enter the join year of the employee: ";
		cin>>joinYear;
	}
	int giveyear(){
		return joinYear;
	}
	string giveName(){
		return empName;
	}
};
class employeeList{
	private:
	int size;
	employee* elist;
	public:
	employeeList(){
		cout<<"Enter Number of Employees: ";
		cin>>size;
		elist= new employee[size]; 
	}
	void write(){
		for(int i=0;i<size;i++ ){
			elist[i].write();
		}
	}
	void read(){
		for(int i=0;i<size;i++ ){
			elist[i].read();
		}
	}
	void bubblesort(){
		for (int i=0;i<size;i++){
			int flag;
			for (int j=i;j<size;j++){
				if(elist[i].giveyear()>elist[j].giveyear()){
					employee temp= elist[j];
					elist[j]=elist[i];
					elist[i]=temp;
					flag++;
				}
			}
			if(flag==0){
				break;
			}
		}
	}
	
	void merge(int start, int end){
		int size=end-start ;
		int mid= size/2+start;
		int n1=mid-start+1;
		int n2=end-mid;
		employee elist1[n1];
		employee elist2[n2];
		
		for(int i=0;i<n1;i++){
			elist1[i]=elist[start+i];
		}
		for(int j=0;j<n2;j++){
			elist2[j]=elist[mid+1+j];
		}
		
		int i=0,j=0;
		int k=start;
		while(i<n1 &&j<n2){
			if(elist1[i].giveyear()<elist2[j].giveyear()){
				elist[k]=elist1[i];
				i++;
				k++;
			}
			else{
				elist[k]=elist2[j];
				j++;
				k++;
			}
		}
		while (i < n1) {
		    elist[k] = elist1[i];
		    i++;
		    k++;
		}

		while (j < n2) {
		    elist[k] = elist2[j];
		    j++;
		    k++;
		}
		
	}
	
	void mergeSort(int start, int end){
		if(start>=end){
			return;
		}
		
		int size=end-start    ;
		int mid= size/2+start;
		mergeSort(start,mid);
		mergeSort(mid+1,end);
		merge(start,end);
		
	}
	int givesize(){
		return size;
	}
};

int main(){
	employeeList elist;
	elist.write();	
	elist.mergeSort(0,elist.givesize()-1);
	elist.read();
	
	
}
