//Fourier Transform

// to do:
// 1) write fourier transform function
    // 1.a) write  integral funtion to get coefficients
    // 1.b) use coefficents and put them in the Fourier series
    // 1.c) use loop to sum the series terms
    // 1.d) return the final Fourier series result (a function y(t))
// 2) graph Fourier transform amplitude(constant An & Bn) vs frequency (f)

#include <TLegend.h>

double integrate (double F[], const int n, double t_initial, double delta_t) // how do I set a variable for an array?
{
    double trap[n+1]; // height of trapezoid aproximation (N+1 points used to make N trapezoids)
    double A_t[n]; // area of each trapezoid step


    // calculate the heights of the trapezoids and areas of each trapezoid
    trap[0] = F[0]; // first height is f(a)
    for (int i=1; i < n; i++)
    {
        trap[i] = F[i]; // height of trapezoid is f(x)

    }
    trap[n] = F[n-1];

    // calculate the areas of N-1 trapezoids and add to total area
    double trap_area = 0;
    A_t[0] = trap[0]*(0.5*delta_t) + 0.5*(trap[1]-trap[0])*(0.5*delta_t);
    trap_area += A_t[0];
    for (int i=1; i < n-1; i++)
    {

        A_t[i] = trap[i]*delta_t + 0.5*(trap[i+1]-trap[i])*delta_t; // area of rectangle + area of triangle;
        trap_area += A_t[i]; // add each area to total area
    }
    A_t[n-1] = trap[n-1]*(0.5*delta_t) + 0.5*(trap[n]-trap[n-1])*(0.5*delta_t);
    trap_area += A_t[n-1];
    cout << "Trap area: " << trap_area << endl;

    return trap_area;
}


//Fourier Transform coefficients
void coeff(int n, int j, double f_j, double y[], double t[], double delta_t,
           double a_N[], double b_N[], double a_0[])
 // it will be used to integrate 1 j value at a time and looped for each j. it will put a_N, b_N, and a_o into
 //a_N[j], b_N[j], a_o[j] arrays to store the constants of each j value
{
    double pi = TMath::Pi();

    double a_N_g[n];
    double b_N_g[n];
    double a_0_g[n];

    // a_N coeff
    for (int i = 0; i < n; i++)
    {
        a_N_g[i] = y[i] * cos(2 * pi * f_j * t[i]);
    }

    // b_N coeff
    for (int i = 0; i < n; i++)
    {
        b_N_g[i] = y[i] * sin(2 * pi * f_j * t[i]);
    }

    // a_0 coeff
    for (int i = 0; i < n; i++)
    {
        a_0_g[i] = y[i] * 1; // a_0 is the average value of the function
    }

    a_N[j] = 2 * integrate(a_N_g, n, t[0], delta_t);
    b_N[j] = 2 * integrate(b_N_g, n, t[0], delta_t);

    // a_0 is the same for every frequency, so only calculate it once
    if (j == 1)
    {
        a_0[0] = integrate(a_0_g, n, t[0], delta_t);
    }
}


void fourier_approx()
{
    double pi = TMath::Pi();

    const int N = 30; // number of frequencies to consider (percisnes)
    const int n = 1000; // steps to integrate
    double t_initial = 0; // start of integration interval
    double t_final = 1; // end of integration interval
    double delta_t = (t_final - t_initial) / n; // step size for integration

    double t_fourier[n];
    double y_fourier[n];

    for (int i = 0; i < n; i++)
    {
        t_fourier[i] = t_initial + i * delta_t;
        y_fourier[i] = 3*sin(5 * pi * t_fourier[i])-2*cos(3 * pi * t_fourier[i]);
    }

    double a_N[N+1];
    double b_N[N+1];
    double a_0[1];

    // calculate Fourier coefficients for each frequency
    for (int j = 1; j <= N; j++)
    {
        double f_j = j; // frequency for this term

        coeff(n, j, f_j, y_fourier, t_fourier, delta_t, a_N, b_N, a_0);
    }

    // this is wrong I need a nested loop 1 that finds y for all n values and on that adds freq for each j value
    double y_fourier[n];

    for (int i = 0; i < n; i++)
    {
        y_fourier[i] = a_0[0] / 2;

        for (int j = 1; j <= N; j++)
        {
            y_fourier[i] += a_N[j] * cos(2 * pi * j * t_fourier[i])
                          + b_N[j] * sin(2 * pi * j * t_fourier[i]);
        }
    }

     // graph Fourier transform amplitude vs frequency (j)
    TGraph *gr_amp = new TGraph(N);

    for (int j = 1; j <= N; j++)
    {
        double amplitude = sqrt(a_N[j]*a_N[j] + b_N[j]*b_N[j]);
        gr_amp->SetPoint(j-1, j, amplitude);
    }

    TCanvas *c_amp = new TCanvas("c_amp", "Fourier Amplitude", 800, 600);
    gr_amp->SetTitle("Fourier Amplitude;Frequency (j);Amplitude");
    gr_amp->SetMarkerStyle(20);
    gr_amp->Draw("AP");

    // graph original wave and total Fourier wave
    TGraph *gr_original = new TGraph(n);
    TGraph *gr_fourier = new TGraph(n);

    for (int i = 0; i < n; i++)
    {
        gr_original->SetPoint(i, t_fourier[i], y_fourier[i]);
        gr_fourier->SetPoint(i, t_fourier[i], y_fourier[i]);
    }

  cout << "Reached c_wave" << endl;
    TCanvas *c_wave = new TCanvas("c_wave", "Fourier Wave Reconstruction", 800, 600);

    gr_original->SetTitle("Fourier Wave Reconstruction;Time (t);y(t)");
    gr_original->SetLineColor(kBlue);
    gr_original->Draw("AL");

    gr_fourier->SetLineColor(kRed);
    gr_fourier->SetLineWidth(2);
    gr_fourier->Draw("L SAME");

    TLegend *leg = new TLegend(0.65, 0.75, 0.88, 0.88);
    leg->AddEntry(gr_original, "Original wave", "l");
    leg->AddEntry(gr_fourier, "Fourier reconstruction", "l");
    leg->Draw();


        cout << "Reached c_components" << endl;
    // graph component waves from the Fourier transform
    TCanvas *c_components = new TCanvas("c_components", "Fourier Component Waves", 800, 600);

    TGraph *gr_component[N];

    for (int j = 1; j <= N; j++)
    {
        gr_component[j-1] = new TGraph(n);

        for (int i = 0; i < n; i++)
        {
            double component = a_N[j] * cos(2 * pi * j * t_fourier[i])
                             + b_N[j] * sin(2 * pi * j * t_fourier[i]);

            gr_component[j-1]->SetPoint(i, t_fourier[i], component);
        }

        if (j == 1)
        {
            gr_component[j-1]->SetTitle("Fourier Component Waves;Time (t);Component Amplitude");
            gr_component[j-1]->Draw("AL");
        }
        else
        {
            gr_component[j-1]->Draw("L SAME");
        }
    }
    gROOT->GetListOfCanvases()->Print();
}