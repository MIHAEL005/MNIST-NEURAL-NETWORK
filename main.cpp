#include <bits/stdc++.h>
using namespace std;

unsigned char uBajt(ifstream &in){
  unsigned char bajt;
  in.read((char*)&bajt,1);
  return bajt;
}
int uInt(ifstream &in){
  unsigned char bajt[4];
  in.read((char *)bajt,4);

   int A =(int)bajt[3]|(int)bajt[2]<<8|(int)bajt[1]<<16|(int)bajt[0]<<24;
  //cout<<"opa"<<(int)bajt[0]<<(int)bajt[1]<<(int)bajt[2]<<" "<<(int)bajt[3]<<endl;
  return A;
}
void ucitajSliku(ifstream &in){
  for(int i=1;i<=28;i++){
      for(int j=1;j<=28;j++){
          unsigned char piksel = uBajt(in);
          //cout<<(int)piksel<<" ";
          if (piksel > 128)
            cout << "#";
          else
            cout << " ";
          //printf("%4u",piksel);
          //if(piksel<125)cout<<0;
          //else cout<<1;
      }
      cout<<endl;
  }
}
void ucitajLabelu(ifstream &in){
  unsigned char labela = uBajt(in);
  cout<<(int)labela<<endl;
}
int main(){

  ifstream inSlika("DATA/TRENING/train-images.idx3-ubyte",ios::binary);
  ifstream inLabela("DATA/TRENING/train-labels.idx1-ubyte",ios::binary);

  int  mnSlika=0,broj_slika=0,broj_redova=0,broj_kolona=0;

  mnSlika=uInt(inSlika);
  broj_slika=uInt(inSlika);
  broj_redova=uInt(inSlika);
  broj_kolona=uInt(inSlika);

  int mnLabela=0,broj_labela=0;

  mnLabela=uInt(inLabela);
  broj_labela=uInt(inLabela);

  cout<<"magic number Slika:"<<mnSlika<<endl;
  cout<<"broj slika:"<<broj_slika<<endl;
  cout<<"broj redova:"<<broj_redova<<endl;
  cout<<"broj kolona:"<<broj_kolona<<endl;
  cout<<endl<<"magic number Labela:"<<mnLabela<<endl;
  cout<<"broj labela:"<<broj_labela<<endl;


  for(int i=1;i<=20;i++){
    ucitajSliku(inSlika);
    ucitajLabelu(inLabela);
    cout<<endl;

  }




  return 0;
}
