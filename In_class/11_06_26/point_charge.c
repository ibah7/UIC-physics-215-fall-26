void point_charge()
// modify code to make a point charge in the center of the potential field with 3 dimentions
{
    // create V[N,N] array for potential field
    const int N = 11; // define the size of the potential field array (odd number)
    const int n = 1; //size of enclosed  charge (point)
    double V[N][N][N];
    double V_charge = 1.0;

    // since theres one point, it will be only one 1 
    //plane which is (N-1)/2


    //i rows and j columns and K depth
    // initialize V to zero fills rows then switches column
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            for (int k = 0; k < N; k++)
            {
                V[i][j][k] = 0.0;
            }
            
        }
    }

    //set the center point to V_charge
    V[(N - 1) / 2][(N - 1) / 2][(N - 1)  / 2] = V_charge;

    // cout the initial potential field to terminal
    for (int j = 0; j < N; j++)
    {
        for (int i = 0; i < N; i++)
        {
            for (int k = 0; k < N; k++)
            {
                printf("%f ", V[i][j][k]);
            }
        }
    }

     // plot points on TH2D based on the j and i locations and graph the 0 columb and the N-1 columb as red
    TCanvas *c1 = new TCanvas("c1", "enclosed Potential Field", 1600, 600);
    c1->Divide(2, 1);
    TH2D *h1 = new TH2D("h", "enclosed Potential Field initial", N, 0, N, N, 0, N);
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            h1->Fill(i, j, V[i][j][(N - 1) / 2]);
        }
    }
    // set the color of the 0 column to red and the N-1 column to blue,  else white
   
    c1->cd(1);
    h1->Draw("colz");

    //averages of the potential field------------------
    // we want to take the average of adjacent points however there
    // are different numbers of adjacent points depending on location
    // corners have 2 adjacent points, edges have 3, and interior points have 4
    // now we add a 3rd dimension to the averaging process
    
    for (int k = 0; k < 5; k++) 
    {
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                for (int k = 0; k < N; k++)
                {
                    double sum = 0.0;
                    int count = 0;

                    if (V[i][j][k] == V_charge)
                    {
                        continue;
                    }

                    else
                    {
                        if (i > 0)
                        {
                            sum += V[i - 1][j][k];
                            count++;
                        }
                        if (i < N - 1)
                        {
                            sum += V[i + 1][j][k];
                            count++;
                        }
                        if (j > 0)
                        {
                            sum += V[i][j - 1][k];
                            count++;
                        }
                        if (j < N - 1)
                        {
                            sum += V[i][j + 1][k];
                            count++;
                        }
                        if (k > 0)
                        {
                            sum += V[i][j][k - 1];
                            count++;
                        }
                        if (k < N - 1)
                        {
                            sum += V[i][j][k + 1];
                            count++;
                        }

                        V[i][j][k] = sum / count;
                    }
                }
            }
        }
    }
        cout << endl << endl;
        // cout the potential field after each iteration to terminal
        for (int j = 0; j < N; j++)
        {
            for (int i = 0; i < N; i++)
            {
                printf("%f ", V[i][j][(N - 1) / 2]);
            }
            printf("\n");
        }
    

    // figure out 3d graphing method
    c1->cd(2);
    TH2D *h2 = new TH2D("h2", "enclosed Potential Field post charge", N, 0, N, N, 0, N);
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            h2->Fill(i, j, V[i][j][(N - 1) / 2]);
        }
    }
    
    c1->cd(2);
    h2->Draw("colz");
}