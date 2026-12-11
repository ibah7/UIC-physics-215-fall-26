
//real pendulum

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


void real_pendulum()
{
 //initial values
    const int N = 30; // number of frequencies to consider (percisnes)
    const int n = 2000;
    double t_max= 100;
    double dt= t_max / n;
    double t_initial = 0; // start of integration interval
    double t_final = 1; // end of integration interval
    double delta_t = (t_final - t_initial) / n; // step size for integration
    // there is two because i don't want to change all the existing code
    double m=1;
    double l= 9.8;
    double g= 9.8;
    double omega_d = 2.0/3;
    double q = 0.5; // drag coefficient
    double F_d = 0.5; // driving force amplitude

    double theta_o_a= 0.2;
    double theta_o_a_degrees= theta_o_a * (180 / 3.141592653589793);
    double theta_o_b= 0.201;
    double theta_o_b_degrees= theta_o_b * (180 / 3.141592653589793);
    double w_o = 0;

    // delta theta vs time -----------------------------------------------------------

    
    //euler-cromer method
    double theta_a[n];
    theta_a[0] = theta_o_a;
    double w_a[n];
    w_a[0] = w_o;
    double t[n];
    double theta_b[n];
    theta_b[0] = theta_o_b;
    double w_b[n];
    w_b[0] = w_o;
    t[0] = 0;
    for (int i = 0; i < n-1; i++)
    {
        t[i+1] = t[i] + dt;
    }
  
   
  
    //TCanvas *c2 = new TCanvas("c2", "Theta vs Time for all aproximation methods", 600, 900);
    TCanvas *c1 = new TCanvas("c1", "Delta Theta vs Time for all driving forces", 600, 900);

    c1->Divide(1, 3);
    //c2->Divide(2, 3);
    double f_d[3] = {0,0.5,1.2};
    for (int j = 0; j < 3; j++)
    {
        for (int i = 0; i < n-1; i++)
        {
            w_a[i+1] = w_a[i] - (g/l) * sin(theta_a[i]) * dt - q * w_a[i] * dt + f_d[j] * sin(omega_d * t[i]) * dt;
            theta_a[i+1] = theta_a[i] + w_a[i+1] * dt;
            /*while (theta_a[i+1] > 3.141592653589793 )
            {
                theta_a[i+1] -= 2 * 3.141592653589793;
            }
            while (theta_a[i+1] < -3.141592653589793 )
            {
                theta_a[i+1] += 2 * 3.141592653589793;
            }*/
        }

       /*
        c2->cd(2*j+1);
        TGraph *theta_vs_time = new TGraph(n,t,theta_a);
        theta_vs_time->SetTitle("Theta vs Time;Time;Theta");
        theta_vs_time->Draw("AL");
        */

         for (int i = 0; i < n-1; i++)
        {
            w_b[i+1] = w_b[i] - (g/l) * sin(theta_b[i]) * dt - q * w_b[i] * dt + f_d[j] * sin(omega_d * t[i]) * dt;
            theta_b[i+1] = theta_b[i] + w_b[i+1] * dt;
            /*while (theta_b[i+1] > 3.141592653589793 )
            {
                theta_b[i+1] -= 2 * 3.141592653589793;
            }
            while (theta_b[i+1] < -3.141592653589793 )
            {
                theta_b[i+1] += 2 * 3.141592653589793;
            }*/
        }


        /*c2->cd(2*j+2);
        TGraph *theta_vs_time_2 = new TGraph(n,t,theta_b);
        theta_vs_time_2->SetTitle("Theta vs Time;Time;Theta");
        theta_vs_time_2->Draw("AL");
        */

        c1->cd(j+1);
        c1->cd(j+1)->SetLogy(1);
        TGraph *delta_theta_vs_time = new TGraph(n,t,theta_a);
        for (int i = 0; i < n; i++)
        {
            delta_theta_vs_time->GetY()[i] = fabs(theta_a[i] - theta_b[i]);
        }
        delta_theta_vs_time->SetTitle("Delta Theta vs Time;Time;Delta Theta");
        delta_theta_vs_time->Draw("AL");

    }
// fourier approximation --------------------------------------------------------------

    double t_fourier[n];
    double y_fourier[n];
    double pi = TMath::Pi();

    for (int i = 0; i < n; i++)
    {
        t_fourier[i] = t_initial + i * delta_t;
        y_fourier[i] = theta_a[i];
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


    for (int i = 0; i < n; i++)
    {
        y_fourier[i] = a_0[0] / 2;

        for (int j = 1; j <= N; j++)
        {
            y_fourier[i] += a_N[j] * cos(2 * pi * j * t_fourier[i])
                          + b_N[j] * sin(2 * pi * j * t_fourier[i]);
        }
    }

     // graph Fourier coefficients a_N and b_N vs frequency
TGraph *gr_a = new TGraph(N);
TGraph *gr_b = new TGraph(N);

for (int j = 1; j <= N; j++)
{
    gr_a->SetPoint(j-1, j, a_N[j]);
    gr_b->SetPoint(j-1, j, b_N[j]);
}

TCanvas *c_amp = new TCanvas("c_amp", "Fourier Coefficients", 1200, 600);
c_amp->Divide(2, 1);

c_amp->cd(1);

gr_a->SetTitle("Fourier Coefficients;Frequency (j);Coefficient");
gr_a->SetMarkerStyle(20);
gr_a->SetMarkerColor(kRed);
gr_a->SetLineColor(kRed);   
gr_a->Draw("ALP");

gr_b->SetMarkerStyle(20);
gr_b->SetMarkerColor(kBlue);
gr_b->SetLineColor(kBlue);
gr_b->Draw("LP SAME");

TLegend *leg_coeff = new TLegend(0.7, 0.75, 0.88, 0.88);
leg_coeff->AddEntry(gr_a, "a_{j} (cosine)", "p");
leg_coeff->AddEntry(gr_b, "b_{j} (sine)", "p");
leg_coeff->Draw();
  

     // power spectrum |Y_n|^2 vs frequency
    c_amp->cd(2);
    

    // graph original wave and total Fourier wave
    TGraph *gr_original = new TGraph(n);
    TGraph *gr_fourier = new TGraph(n);

    for (int i = 0; i < n; i++)
    {
        gr_original->SetPoint(i, t_fourier[i], y_fourier[i]);
        gr_fourier->SetPoint(i, t_fourier[i], y_fourier[i]);
    }


//not working
   
  cout<<endl << "Reached c_wave" << endl<<endl;

    TCanvas *c_wave = new TCanvas("c_wave", "Fourier Wave Reconstruction", 1200, 1200);
    c_wave->Divide(1,2);
    c_wave->cd(1);
    TGraph *gr_wave = new TGraph(n);
    for (int i = 0; i < n; i++)
    {
        gr_wave->SetPoint(i, t_fourier[i], y_fourier[i]);
    }
    gr_wave->SetLineColor(kGreen);
    gr_wave->SetLineWidth(2);
    gr_wave->Draw("L SAME");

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





        cout<<endl << "Reached c_components" << endl<<endl;
    // graph component waves from the Fourier transform
    c_wave->cd(2);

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
   

  
   

    // omega vs theta graph
}