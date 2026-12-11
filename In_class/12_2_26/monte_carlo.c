void monte_carlo()
{
    //const int n = 1000; // number of samples
    int a=4;
    int c=1;
    const int M=9;
    int x[M+1]; // array to store the samples
    x[0] = 3.0;
    double y[M+1]; // array to store the samples
    y[0] = 3.0;
    for (int i = 0; i < M - 1; i++)
    {
        x[i+1]= (a*x[i]+c)%M;
        y[i] = 0; // initialize y[i] to 0
    }
    // for (int i = 0; i < M - 1; i++)
    // {
    //     double(y[i]);
    //     y[i] = (x[i]*1.0)/(M-1);
    //      cout << x[i] << ", " << y[i] << endl;
    // }
   //graph xi vs yi

   // graph x[i] vs x[i+4] to find correlation

   // gausian distribution
   for (int i = 0; i < M; i++)
   {
       y[i] = exp(-0.5 * (x[i] - 3.0) * (x[i] - 3.0)); // Gaussian distribution centered at 3.0
   }
    TCanvas *wave = new TCanvas("gaussian", "Gaussian Distribution", 800, 600);
    TGraph  *gaussian = new TGraph(); // y_0 = exp(-k * (x_0 - dx*i) * (x_0 - dx*i)); // initial amplitude at the wave source
     for (int i = 0; i < M; i++)
        {
            gaussian->GetY()[i] = y[i];
        }
    gaussian->Draw("AL")
