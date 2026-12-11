#include <TGraph.h>

void extra_credit_3()
{
     // initialization
    const int n = 1000; //points
    const int I = 100; // (i) lenght segments
    double L = 1; // total length
    double dx = L / I; // segment length (0.005)
    double c = 300; // wave speed
    double dt = dx/c; // time step
    double R = c * dt / dx; // Courant number

    double k = 1000; // wave number
    double x_0 = 0.3; // initial position of the wave source
    int initial_x = (int)(x_0 / dx);
    double y_0[I]; // initial amplitude array


     for (int i = 0; i < I; i++)
    {
        y_0[i] = exp(-k * (dx*i - x_0) * (dx*i - x_0)); // initial amplitude at the wave source
    }

    TCanvas *wave = new TCanvas("c", "Wave Propagation", 800, 600);
    TH1D *h = new TH1D("h", "Initial Amplitude", I, 0, L);
    for (int i = 0; i < I; i++)
    {
        h->SetBinContent(i+1, y_0[i]);
    }
    h->Draw( "AL");
    
   

    // add random points
    double x_point;
    double y_point;
    double out = 0;
    double in = 0;
     TGraph *g = new TGraph(n);
     g->SetTitle(";Position x (m);Displacement y (m)");
    for (int i = 0; i < n; i++)
    {
        x_point =  gRandom->Rndm();
        y_point =  gRandom->Rndm();
        g-> SetPoint(x_point,y_point);
        g->SetMarkerStyle(20);

        if (y_point > exp(-k * (x_point - x_0) * (x_point - x_0)))
        {
            out= out + 1;
            g-> SetMarkerColor(kRed);
        }
        else
        {
            in = in + 1;
            g-> SetMarkerColor(kGreen);
        }
     
    g-> Draw("AP same");
   

        


      
    }

}