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
vector<unsigned char> ucitajSliku(ifstream &in){
  vector <unsigned char> slika;
  for(int i=1;i<=28;i++){
      for(int j=1;j<=28;j++){
          unsigned char piksel = uBajt(in);
          slika.push_back(piksel);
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
  return slika;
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
vector <double> VekxMat(vector<unsigned char> a,vector<vector<double>>b ){

    if(a.size()!=b[0].size()){
        cout<<"lose dimenzije matrica"<<endl;
        exit(0);
    }
    vector<double> vek;

    vek.resize(b[0].size());

    for(int i=0;i<b.size();i++)
        for(int j=0;j<b[0].size();j++)
            vek[i]+= (double)a[j] * b[i][j];

    return vek;
}
unsigned char ucitajLabelu(ifstream &in){
  unsigned char labela = uBajt(in);
  cout<<(int)labela<<endl;
  return labela;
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

  vector <vector<double>> W1;
  vector<double> H1;
  vector<double> Z1;
  vector <double> b1;

  for(int i=0;i<64;i++){
    vector <double > a;
    for(int j=0;j<784;j++){
      a.push_back((double)(rand()%4)/5  );
      if(rand()%2==0)a[j]*=-1;
      if(rand()%4)a[j]+=1;
    }
    W1.push_back(a);
  }
  for(int i=0;i<64;i++){
      b1.push_back((double)(rand()%4)/5  );
      if(rand()%2==0)b1[i]*=-1;
      if(rand()%4)b1[i]+=1;
  }



  for(int i=1;i<=20;i++){
    vector <unsigned char> slika;
    vector <unsigned char> labela;

    slika= ucitajSliku(inSlika);

    ucitajLabelu(inLabela);
    cout<<endl;

    H1=VekxMat(slika,W1);

    for(int i=0;i<H1.size();i++)
        H1[i]+=b1[i];


  }




  return 0;
}
