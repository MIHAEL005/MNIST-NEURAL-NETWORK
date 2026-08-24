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
vector<vector <double>> pomnoziMat(vector<vector<double>> a,vector<vector<double>>b ){

    if(a[0].size()!=b.size()){
        cout<<"lose dimenzije matrica"<<endl;
        exit(0);
    }
    vector<vector<double>> mat;

    mat.resize(a.size());
    for(int i=0;i<mat.size();i++)
      mat[i].resize(b[0].size());

    for(int i=0;i<a.size();i++)
        for(int j=0;j<b[0].size();j++)
            for(int z=0;z<a[i].size();z++)
                mat[i][j]+= a[i][z] * b[z][j];

    return mat;
}
int main(){

  ifstream in("DATA/TRENING/train-images.idx3-ubyte",ios::binary);
  int  mn=0,broj_slika=0,broj_redova=0,broj_kolona=0;

  mn=uInt(in);
  broj_slika=uInt(in);
  broj_redova=uInt(in);
  broj_kolona=uInt(in);


  cout<<mn<<endl;
  cout<<broj_slika<<endl;
  cout<<broj_redova<<endl;
  cout<<broj_kolona<<endl;

  for(int i=1;i<=3;i++){
    ucitajSliku(in);
    cout<<endl;

  }




  return 0;
}
