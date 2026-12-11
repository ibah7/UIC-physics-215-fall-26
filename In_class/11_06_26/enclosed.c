void enclosed()
{
    // create V[N,N] array for potential field
    const int N = 10; // define the size of the potential field array
    const int n = 6; //size of enclosed  charge (square)
    double V[N][N];
    double V_charge = 1.0;


    //i rows and j columns
    // initialize V to zero fills rows then switches column
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            V[i][j] = 0.0;
        }
    }

    //set i=0 to V[0][j] = -1.0 for all j
    for (int j = 0; j < N; j++)
    {
        for (int i = 0; i < N; i++)
        {
            if (j > (N - n) / 2 && j < N - (N - n) / 2 -1 &&
                i > (N - n) / 2 && i < N - (N - n) / 2-1)
            {
                V[i][j] = V_charge;
            }
            else
            {
                V[i][j] = 0.0;
            }
        }
        
    
    }

    // cout the initial potential field to terminal
    for (int j = 0; j < N; j++)
    {
        for (int i = 0; i < N; i++)
        {
            printf("%f ", V[i][j]);
        }
        printf("\n");
    }

     // plot points on TH2D based on the j and i locations and graph the 0 columb and the N-1 columb as red
     TCanvas *c1 = new TCanvas("c1", "enclosed Potential Field", 1600, 600);
    c1->Divide(2, 1);
    TH2D *h1 = new TH2D("h", "enclosed Potential Field initial", N, 0, N, N, 0, N);
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            h1->Fill(i, j, V[i][j]);
        }
    }
    // set the color of the 0 column to red and the N-1 column to blue,  else white
   
    c1->cd(1);
    h1->Draw("colz");

    //averages of the potential field------------------
    // we want to take the average of adjacent points however there
    // are different numbers of adjacent points depending on location
    // corners have 2 adjacent points, edges have 3, and interior points have 4
    
   / for (int k = 0; k < 5; k++) 
    {
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                double sum = 0.0;
                int count = 0;

                if (V[i][j] == V_charge)
                {
                    continue;
                }

                else
                {
                    if (i > 0)
                    {
                        sum += V[i - 1][j];
                        count++;
                    }
                    if (i < N - 1)
                    {
                        sum += V[i + 1][j];
                        count++;
                    }
                    if (j > 0)
                    {
                        sum += V[i][j - 1];
                        count++;
                    }
                    if (j < N - 1)
                    {
                        sum += V[i][j + 1];
                        count++;
                    }

                    V[i][j] = sum / count;
                }
            }
        }

        cout << endl << endl;
        // cout the potential field after each iteration to terminal
        for (int j = 0; j < N; j++)
        {
            for (int i = 0; i < N; i++)
            {
                printf("%f ", V[i][j]);
            }
            printf("\n");
        }
    }

    
    c1->cd(2);
    TH2D *h2 = new TH2D("h2", "enclosed Potential Field post charge", N, 0, N, N, 0, N);
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            h2->Fill(i, j, V[i][j]);
        }
    }
    
    c1->cd(2);
    h2->Draw("colz");
}