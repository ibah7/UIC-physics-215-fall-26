// bucket sort
/*
start with group of numbers (0-9)
sort in order of lowest to highest with bucket sort
buckets {0}{1}{2}{3}{4}{5}{6}{7}{8}{9}
bucket size 10

1) Fist make smaller buckets
2) take number from group and put into designated bucket (5 -> bucket{5})
3) pour out sorted buckets smallest bucket to largest bucket

*/
{
    const int N=10; //group size
    int group[N] = {3,2,9,8,5,4,6,7,1}; //initial unsoreted values
    int bucket[N]; 
    int count[N]; // figure out counts to see how many time 1 value repeats
    int values[N];
    for (int i = 0; i < N; i++) //puts into bucketes
    {
        cout << group[i]<< " ";
        bucket[group[i]] = group[i];
        count[group[i]]++;
    }
    cout <<endl;
  

    for (int j=0; j < N; j++) // gets ride of 0s
    {
        for (int k = 0; k < N; k++)
        {
            if (bucket[k] > 0)
            {
                values[k]= bucket[k];
                
            
            }
            
        }
       
        cout << values[j]<< " ";
    }
    


   
    // label axis i vs group[i]
    TH1D* hist1 = new TH1D("hist1","unsorted group", 10, 0,10);
    for (int i = 0; i < N; i++)
    {
        hist1->Fill(i + 1, group[i]);
    }

    // label i vs values[i]
    TH1D* hist2 = new TH1D("hist2","sorted values", 10, 0,10);
    for (int i = 0; i < N; i++)
    {
        hist2->Fill(i + 1, values[i]);
    }
    
    TCanvas* c1 = new TCanvas("c1","Bucket Sort",800,600);
    c1->Divide(2,1);
    c1->cd(1);
    hist1->Draw();
    c1->cd(2);
    hist2->Draw();

   
}