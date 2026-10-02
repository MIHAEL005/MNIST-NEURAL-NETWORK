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
vector<double> ucitajSlikuBMP(ifstream &in){
  vector <double> slika(28*28);
  in.seekg(54, ios::beg);
  for(int i=0;i<=27;i++){
      for(int j=0;j<=27;j++){
          unsigned char piksel1 = uBajt(in);
          unsigned char piksel2 = uBajt(in);
          unsigned char piksel3 = uBajt(in);
          slika[(27-i)*28+j]=((double)(piksel1)/255.0);
      }
  }
  return slika;
}
vector<vector<double>> ucitajSliku(ifstream &in){
  vector<vector <double>> slika;
  for(int i=1;i<=28;i++){
      vector <double > red;
      for(int j=1;j<=28;j++){

          unsigned char piksel = uBajt(in);
          red.push_back((double)(piksel)/255.0);
          //cout<<(int)piksel<<" ";
          /*
          if (piksel > 128)
            cout << "#";
          else
            cout << " ";
            */
          //printf("%4u",piksel);
          //if(piksel<125)cout<<0;
          //else cout<<1;
      }
      slika.push_back(red);
     // cout<<endl;
  }
  return slika;
}
vector<vector <double>> pomnoziMat(vector<vector<double>> &a,vector<vector<double>>&b ){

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
vector <double> VekxMat(vector<double> &a,vector<vector<double>> &b ){
    if(a.size()!=b[0].size()){
        cout<<"lose dimenzije matrica"<<endl;
        exit(0);
    }
    vector<double> vek;

    vek.resize(b.size());

    for(int i=0;i<b.size();i++)
        for(int j=0;j<b[0].size();j++)
            vek[i]+= (double)a[j] * b[i][j];

    return vek;
}
unsigned char ucitajLabelu(ifstream &in){
  unsigned char labela = uBajt(in);
 // cout<<(int)labela<<endl;
  return labela;
}
double sigmoid(double x){
  return 1.0/ (1.0 + exp(-x));
}

struct cvor{
  int labela;
  int suma;

  bool operator<(const cvor& drugi) const {
        return suma < drugi.suma;
    }
};

int main(){

  ifstream inSlika("DATA/TRENING/train-images.idx3-ubyte",ios::binary);
  ifstream inLabela("DATA/TRENING/train-labels.idx1-ubyte",ios::binary);
  ifstream inSlikaTest("DATA/TEST/t10k-images.idx3-ubyte",ios::binary);
  ifstream inLabelaTest("DATA/TEST/t10k-labels.idx1-ubyte",ios::binary);

  int  mnSlika=0,broj_slika=0,broj_redova=0,broj_kolona=0;

  mnSlika=uInt(inSlika);
  broj_slika=uInt(inSlika);
  broj_redova=uInt(inSlika);
  broj_kolona=uInt(inSlika);

  int mnLabela=0,broj_labela=0;

  mnLabela=uInt(inLabela);
  broj_labela=uInt(inLabela);

  /*
  cout<<"magic number Slika:"<<mnSlika<<endl;
  cout<<"broj slika:"<<broj_slika<<endl;
  cout<<"broj redova:"<<broj_redova<<endl;
  cout<<"broj kolona:"<<broj_kolona<<endl;
  cout<<endl<<"magic number Labela:"<<mnLabela<<endl;
  cout<<"broj labela:"<<broj_labela<<endl;
  */


  vector <vector<double>> W1;
  vector<double> Z1;
  vector <double> b1;

  vector <vector<double>> W2;
  vector<double> Z2;
  vector <double> b2;

  vector<vector<vector <double>>> filteri;
  vector<vector<vector <double>>> mape;


  default_random_engine gen;
  gen.seed(123);
  uniform_real_distribution<double> d(-0.05,0.05);

  for(int i=0;i<64;i++){
    vector <double > a;
    for(int j=0;j<26*26;j++)
      a.push_back(d(gen));
    W1.push_back(a);
  }
  for(int i=0;i<64;i++){
      b1.push_back(d(gen));
  }

  for(int i=0;i<10;i++){
    vector <double > a;
    for(int j=0;j<64;j++)
      a.push_back(d(gen));
    W2.push_back(a);
  }

  for(int i=0;i<10;i++){
      b2.push_back(d(gen) );
  }



   for(int i=0;i<1;i++){
      vector <vector<double>>z;
      for(int j=0;j<3;j++){
          vector <double> a;
          for(int k=0;k<3;k++){
              a.push_back(d(gen));
          }
          z.push_back(a);

      }
      filteri.push_back(z);
  }



  /*
  filteri.push_back({{1,1,1},{0,0,0},{-1,-1,-1}});
  filteri.push_back({{1,0,-1},{1,0,-1},{1,0,-1}});
*/




  /*
  for(int i=0;i<8;i++){
      for(int j=0;j<3;j++){

          for(int k=0;k<3;k++){
              cout<<filteri[i][j][k]<<" ";
          }
          cout<<endl;

      }
      cout<<endl;
  }
  */

   vector <vector<double>> newW2;
   vector <vector<double>> newW1;





   vector <double> slike[60000];
   vector <double> labele;

for(int epoh=0;epoh<1;epoh++){
  for(int x=1;x<=6000;x++){
    newW1.clear();
    newW2.clear();
    vector<vector <double>> slika;
    vector <double> res(10);
    double labela;
    vector<double> H1,H2;



    slika= ucitajSliku(inSlika);
    //if(epoh==0)slike[i-1]=slika;

    labela=(double)ucitajLabelu(inLabela);
    if(epoh==0)labele.push_back(labela);

    vector <double> vek;
    vector<vector<double>> skup;

    for(int i=0;i<1;i++){
        for(int r=0;r<26;r++){
            for(int k=0;k<26;k++){
                double blok=0;
                for(int j=0;j<3;j++){
                    for(int z=0;z<3;z++){
                        blok+=slika[r+j][k+z] * filteri[i][j][z];
                    }
                }
                vek.push_back(blok);
            }
        }
    }






    //cout<<endl;
    res[labela]=1;

    Z1=VekxMat(vek,W1);

    for(int i=0;i<Z1.size();i++)
        Z1[i]+=b1[i];

    for(int i=0;i<Z1.size();i++)
        H1.push_back(sigmoid(Z1[i]));

    Z2=VekxMat(H1,W2);

    for(int i=0;i<Z2.size();i++)
        Z2[i]+=b2[i];

    for(int i=0;i<Z2.size();i++)
        H2.push_back(sigmoid(Z2[i]));



    vector <double> Delta2(W2.size());
    double lr=0.01;

    for(int k=0;k<res.size();k++){
        double eror=0;
        eror = res[k] - H2[k];

        double delta2= 2*eror * H2[k]*(1 - H2[k]);

        Delta2[k]=delta2;

        vector <double> red(W2[0].size());
        for(int i=0;i<W2[k].size();i++){
            red[i]=W2[k][i] + delta2 * H1[i] *lr;
        }
        newW2.push_back(red);

        b2[k]+= delta2 *lr;


    }
    vector <double> Delta1(W1.size());

    for(int k=0;k<W1.size();k++){
        double suma=0;

        for(int i=0;i<W2.size();i++)
            suma+= W2[i][k] * Delta2[i];



        double delta1 = suma * H1[k] * (1 - H1[k]) ;
        Delta1[k]=delta1;

        vector <double> red2(W1[0].size());
        for(int i=0;i<W1[0].size();i++){
           red2[i]=W1[k][i]+ delta1 * vek[i] * lr;
        }
        newW1.push_back(red2);

        b1[k]+= delta1 * lr;
    }

    vector <double> Delta0(26*26);

    for(int i=0;i<26*26;i++){
        for(int j=0;j<64;j++){
              Delta0[i]+=W1[j][i]*Delta1[j];
        }
    }

    vector <vector<double>> DelFil(3,vector<double>(3));


    for(int r=0;r<26;r++){
        for(int k=0;k<26;k++){

            int index= r*26+k;

            for(int i=0;i<3;i++){
                for(int j=0;j<3;j++){
                    DelFil[i][j]+= slika[r+i][k+j]*Delta0[index];
                }
            }
        }
    }
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            filteri[0][i][j]+= lr* DelFil[i][j];
        }
    }















    W1=newW1;
    W2=newW2;

    if(x%10000==0)cout<<"zavrseno 10000 slika"<<endl;

  }
  inSlika.clear();
  inLabela.clear();
  inSlika.seekg(16, ios::beg);
  inLabela.seekg(8, ios::beg);
  cout<<"zavrsena " << epoh <<" -ta epoha"<<endl;

}
/// TESTTT




cout<<"zavrsio trening "<<endl;
cout<<"krecem test"<<endl;



  int  mnSlikaTest=0,broj_slikaTest=0,broj_redovaTest=0,broj_kolonaTest=0;

  mnSlikaTest=uInt(inSlikaTest);
  broj_slikaTest=uInt(inSlikaTest);
  broj_redovaTest=uInt(inSlikaTest);
  broj_kolonaTest=uInt(inSlikaTest);

  int mnLabelaTest=0,broj_labelaTest=0;

  mnLabelaTest=uInt(inLabelaTest);
  broj_labelaTest=uInt(inLabelaTest);

  /*
  cout<<"magic number Slika:"<<mnSlikaTest<<endl;
  cout<<"broj slika:"<<broj_slikaTest<<endl;
  cout<<"broj redova:"<<broj_redovaTest<<endl;
  cout<<"broj kolona:"<<broj_kolonaTest<<endl;
  cout<<endl<<"magic number Labela:"<<mnLabelaTest<<endl;
  cout<<"broj labela:"<<broj_labelaTest<<endl;
  */


  double preciznost=0;


  for(int a=0;a<10000;a++){
    vector<vector <double>> slika;
    double labela;
    vector<double> H1,H2;



    slika= ucitajSliku(inSlikaTest);

    labela=(double)ucitajLabelu(inLabelaTest);


    vector <double> vek;

    for(int i=0;i<1;i++){
        for(int r=0;r<26;r++){
            for(int k=0;k<26;k++){
                double blok=0;
                for(int j=0;j<3;j++){
                    for(int z=0;z<3;z++){
                        blok+=slika[r+j][k+z] * filteri[i][j][z];
                    }
                }
                vek.push_back(blok);
            }
        }
    }

    /*
    string odobrenje;


    cin>>odobrenje;
    if(odobrenje=="q")return 0;
    ifstream moja_slika("cifra.bmp", ios::binary);


    slika=ucitajSlikuBMP(moja_slika);
    */

    /*
    slika= ucitajSliku(inSlikaTest);

    labela=(double)ucitajLabelu(inLabelaTest);
    //cout<<endl;
    */


    Z1=VekxMat(vek,W1);

    for(int i=0;i<Z1.size();i++)
        Z1[i]+=b1[i];

    for(int i=0;i<Z1.size();i++)
        H1.push_back(sigmoid(Z1[i]));

    Z2=VekxMat(H1,W2);

    for(int i=0;i<Z2.size();i++)
        Z2[i]+=b2[i];

    for(int i=0;i<Z2.size();i++)
        H2.push_back(sigmoid(Z2[i]));

    double pred=0,maxi=0;
    for(int i=0;i<10;i++){
        if(H2[i]>maxi){
          maxi=H2[i];
          pred=i;
        }
    }


    /*
    priority_queue <struct cvor> Pq;


    double mini=1e9,br_slike=0;
    for(int i=0;i<60000;i++){
        double suma=0;
        for(int j=0;j<784;j++){
            suma+= (slike[i][j]-slika[j])*(slike[i][j]-slika[j]);
            if (Pq.size() == 13 && suma > Pq.top().suma) {
                break;
            }
        }
        struct cvor Pom;
        Pom.labela=labele[i];
        Pom.suma=suma;
        Pq.push(Pom);

        if(Pq.size()>13)Pq.pop();
    }
    vector<int> poj(10);
    while(Pq.size()){
       poj[Pq.top().labela]++;
       Pq.pop();
    }

    double pred=0,maxi=0;
    for(int i=0;i<10;i++){
        if(poj[i]>maxi){
          maxi=poj[i];
          pred=i;
        }
    }
    //cout<<pred<<endl;
    */

    if(pred == labela )preciznost++;

//    moja_slika.seekg(0);

    }

  cout<<preciznost/10000<<endl;





  return 0;
}
/*
  784
   |
   v
   64
   |
   v
   10




*/
