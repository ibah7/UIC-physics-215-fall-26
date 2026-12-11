
// hold constant temp on ends and initial temp in of rod is
// uniform and over time temp will change to a linear distribution
// make a temp vs x vs time graph

// we'll say the rod is aluminum

void insulated_rod()
{
    const int N= 10; //number of segments in the rod
    const int M= 200; //number of time steps
    double L= 1.0; //length of the rod
    double dx= L/N; //segment length
    double dt= 10; //time step
    double T_end= 0.0; //temperature at the ends
    double T_init= 100.0; //initial temperature

    //aluminum properties
    double C = 900.0; //specific heat capacity of aluminum (J/kg*K)
    double k = 237.0; //thermal conductivity of aluminum (W/m*K)
    double A = 0.01; //cross-sectional area of the rod (m^2)
    double rho = 2700.0; //density of aluminum (kg/m^3)

    //calulated values
    double m = rho * A * L; //mass of the rod (kg)
    double alpha = k*dt / (rho * C * dx * dx); //thermal diffusivity (m^2/s)

    //arays
    double T[N]; //temperature array
    double T_new[N]; //new temperature array

    for (int i = 0; i < N; i++) 
    {
        T[i] = T_init; //initialize temperature

    }
    T[0] = T_end; //set left end temperature
    T[N-1] = T_end; //set right end temperature

    TCanvas *canvas = new TCanvas("canvas", "Temperature Distribution", 1000, 800);
    TH2D *hist = new TH2D("hist", "Temperature Distribution;Position (m);Time (s);Temperature (C)", N, 0, L, M, 0, M*dt);

    for (int j = 0; j < M; j++) // for each time step
    {
        for (int i = 1; i < N-1; i++) // for each segment except the ends
        {
            T_new[i] = T[i] + alpha * (T[i+1] - 2*T[i] + T[i-1]); //update temperature
        }
        for (int i = 1; i < N-1; i++) //new -> current
        {
            T[i] = T_new[i]; //copy new temperature to old temperature
        }
         for (int i = 0; i < N; i++)
        {
            hist->SetBinContent(i+1, j+1, T[i]); //fill histogram with temperature data
        }
    }
    hist->Draw("surf1z");
}