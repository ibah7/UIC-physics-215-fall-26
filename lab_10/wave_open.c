// waves
// gaussian pluck wave propagation
// This function simulates the propagation of a wave using the finite difference method.

// Left end is fixed; right end is free (one-sided finite difference).

#include "TLatex.h"
void wave_open()
{
    int snap = 10;
    int saved = 0;

    // initialization
    const int n = 100; //time steps
    const int I = 100; // (i) lenght segments
    double L = 1; // total length
    double dx = L / I; // segment length (0.005)
    double c = 300; // wave speed
    double dt = dx/c; // time step
    double R = c * dt / dx; // Courant number

    double k = 1000; // wave number
    double x_0 = L/2; // initial position of the wave source
    int initial_x = (int)(x_0 / dx);
   

    // y[i-1] =/= y_prev [i] i is lenght n is time y[i][n-1] = y_prev[i][n]
    double y[I]; // current time steps y values
    double y_prev[I]; // previous time steps y values
    double y_next[I]; // next time steps y values

    // Boundary conditions:
    // Left end is fixed: y(t, 0) = 0.
    // Right end is free: it is NOT forced to remain at zero.
    y[0] = 0;
    y_prev[0] = 0;
    y_next[0] = 0;

    TCanvas *waves = new TCanvas("waves", "Wave Propagation", 800, 600);

    for (int i = 1; i < I - 1; i++) //initialize y
    {
        y[i] = 0;
        y_prev[i]=0;
        y_next[i]=0;
    }
    double y_0[I];
    for (int i = 0; i < I; i++)
    {
        y_0[i] = exp(-k * (x_0 - dx*i) * (x_0 - dx*i)); // initial amplitude at the wave source
        y[i] = y_0[i]; // set the initial y values to the initial amplitude
        y_prev[i] = y_0[i]; // set the previous y values to the initial amplitude
    }

    // Enforce the fixed left boundary after loading the initial Gaussian.
    y[0] = 0;
    y_prev[0] = 0;

    cout << "pluck at ("<< initial_x << "," << y[initial_x] <<")" << endl;

    for (int t = 0; t < n; t++) // repeat for each time step
    {
        for (int i = 1; i < I - 1; i++) // interior points
        {
            y_next[i] = 2 * (1 - R * R) * y[i] - y_prev[i] + R * R * (y[i + 1] + y[i - 1]);
        }

        // Free right end: use the one-sided spatial difference 
        // y_tt(I-1) = c^2 * [y(I-2) - y(I-1)] / dx^2
        y_next[I - 1] = 2 * y[I - 1] - y_prev[I - 1] + R * R * (y[I - 2] - y[I - 1]);
        
    
        // graph
        TGraph *g = new TGraph(I);
        for (int i = 0; i < I; i++)
        {
            g->SetPoint(i, i * dx, y[i]);
            //cout << "graphed point (" << i * dx << "," << y[i] << ")" << endl;
        }
        //delay(1000); 
        g->Draw("AL");
        g->SetTitle(";Position x (m);Displacement y (m)");
        g->GetXaxis()->SetLimits(0, L);
        g->SetMinimum(-1.1);
        g->SetMaximum(1.1);
        TLatex *timeLabel = new TLatex();
        timeLabel->SetNDC();
        timeLabel->SetTextSize(0.035);
        // Display current time step
        timeLabel->DrawLatex(0.72, 0.90, Form("Time step: %d", t));
        waves->Update();
        gSystem->ProcessEvents();
        gSystem->Sleep(100); // Sleep for 100 milliseconds to slow down the animation  
        
        if (t == 0) // save the initial state
        {
            waves->SaveAs("open_wave.png");
        }

        
        // save snap amount of time steps and stop when saved reaches snap each snap should be evenly spaced
        if (saved < snap && t + 1 >= round((saved + 1) * (double)n / snap))
        {
            char filename[50];
            sprintf(filename, "open_wave_%d.png", saved);

            waves->SaveAs(filename);
            saved++;
        }

        // update arrays for the next time step
        // Shift the time levels for all points except the fixed left endpoint.
        // Include I-1 because the right endpoint is free and must evolve.
        for (int i = 1; i < I; i++)
        {
            y_prev[i] = y[i];
            y[i] = y_next[i];
        }

        // Keep the left endpoint fixed at every time step.
        y[0] = 0;
        y_prev[0] = 0;
        y_next[0] = 0;
        
    }

    
}