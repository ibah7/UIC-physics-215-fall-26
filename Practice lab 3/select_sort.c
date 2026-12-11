/*
selcect sort takes the smallest value in a set the moves it to the front
then, starting from the second element (after the previous smallest value we put in the front)
it starts again and finds the next smallest value and moves it to the front of the remaining values
this is done until the array is in perfect order

How: have a temp value that starts at the first element and then compares that to the next element
if the next element is smaller than the temp value then the temp value is replaced with that next
at the end of the loop the temp value is the smallest value and it is then swapped with the first element
then the next loop starts at the second element and repeats until the array is in perfect order
*/

{
    
    const int N = 6;
    int group[N];
    for (int i = 0; i < N; i++)
    {
        group[i] = rand() % 9 + 0; //random number between 0 and 9
        cout << group[i] << " ";
    }

    int temp;

    // label axis i vs group[i]
    TH1D* hist1 = new TH1D("hist1","unsorted selection group", 10, 0,10);
    for (int i = 0; i < N; i++)
    {
        hist1->Fill(i + 1, group[i]);
    }


    for (int k = 0; k < N-1; k++)
    {
        for (int j = 0; j < N-1; j++)
        {
            cout << group[j] << " ";
        }
        cout << endl;

        for (int i = k+1; i < N; i++)
        {
            if (group[i] < group[k])
            {
                //switches group[i] with group[k]
                temp = group[i];
                group[i] = group[k];
                group[k] = temp;
            }
        }
    }

    // label i vs values[i]
    TH1D* hist2 = new TH1D("hist2","sorted selection values", 10, 0,10);
    for (int i = 0; i < N; i++)
    {
        hist2->Fill(i + 1, group[i]);
    }
    
    TCanvas* c1 = new TCanvas("c1","Selection Sort",800,600);
    c1->Divide(2,1);
    c1->cd(1);
    hist1->Draw();
    c1->cd(2);
    hist2->Draw();

}