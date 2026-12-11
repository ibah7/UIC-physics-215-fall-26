/*

bubble sort takes an element E[i] that compairs that to the next element E[i+1] 
and if E[i] is greater than E[i+1] then temp= E[i+1], E[i+1] = E[i], E[i] = temp
doing this effectively switches the values which we do until A) E[i+1] > E[i] or B
i = N-1 (it reached the end  of the array so it is the last element)
in the loop compair each bubble regarless of the switch
loop this loop to repeat until it is in perfect order (0 to n^2 times)

*/

{

    const int N = 6;
    int group[N];
    for (int i = 0; i < N; i++)
    {
        group[i] = rand() % 9 + 0; //random number between 0 and 9
        cout << group[i] << " ";
    }

    int temp = -1;

     // label axis i vs group[i]
    TH1D* hist1 = new TH1D("hist1","unsorted bubble group", 10, 0,10);
    for (int i = 0; i < N; i++)
    {
        hist1->Fill(i + 1, group[i]);
    }

    // make inner loop to sort through bubbles once then chech that works
    // make outer loop to repeat the inner loop until it is in perfect order

     for (int j = 0; j < N-1; j++)
        {
            cout << group[j] << " ";
        }
        cout << endl;

    for (int k = 0; k < N-1; k++)
    {
       

        for (int i = 0; i < N-1; i++)
        {
            if (group[i] > group[i+1])
            {
                //switches group[i] with group[i+1]
                temp = group[i];
                group[i] = group[i+1];
                group[i+1] = temp;
            }


        }
        if (temp == -1)
        {
            // no switches were made so the array is in perfect order and we can break out of the loop
            break;
        }
        else
        {
            for (int j = 0; j < N-1; j++)
            {
                cout << group[j] << " ";
            }
            cout << endl;
            temp = -1;
        }

    }

    // label i vs values[i]
    TH1D* hist2 = new TH1D("hist2","sorted bubble values", 10, 0,10);
    for (int i = 0; i < N; i++)
    {
        hist2->Fill(i + 1, group[i]);
    }

    
    TCanvas* c1 = new TCanvas("c1","Bubble Sort",800,600);
    c1->Divide(2,1);
    c1->cd(1);
    hist1->Draw();
    c1->cd(2);
    hist2->Draw();

    
    

}