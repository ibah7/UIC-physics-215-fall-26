//coffee creamer problem
// start with a bunch of particles at x = 0
// let them diffuse randomly in 1D
// observe the spread over time

void diffusion()
{
    int num_particles = 10000;
    int bins = 100;
    int t = 300;
    int snap = 10;
    int saved = 0;

    // smth about delta_t =< (delta_x)^2/(2D)
    
    double x[bins];
    double x_next[bins];
    for (int i = 0; i < bins; i++)
    {
        x[i] = 0;
    }
    x[bins/2] = num_particles;

    for (int i = 0; i < bins; i++)
    {
        cout << x[i] << " ";
        x_next[i] = 0;
    }
    

    TCanvas *c = new TCanvas("c", "Diffusion", 800, 600);
    TH1D *h = new TH1D("h", "Particle Positions", bins, -10, 10);
    h->GetXaxis() -> SetLimits(0, bins);
    h->SetMinimum(0);
    h->SetMaximum(num_particles);

     for (int i = 0; i < bins; i++)
        {
            h->SetBinContent(i+1, x[i]);
        }
        h->Draw();
        c->Update();

    c->SaveAs("diffusion_0.png");
    saved++;

   for (int step = 0; step < t; step++)
    {
       
         double n = gRandom->Rndm();
         // 1-n precent goes left n percent goes right
      //  cout << n << " percent right " << 1-n << " percent left"<< endl;

        
        for (int i = 0; i < bins; i++)
        {
           
            
            if (i == 0) // Leftmost bin
            {
                x_next[i + 1] += x[i];
            }
            else if (i == bins - 1) // Rightmost bin
            {
                x_next[i - 1] += x[i];
            }
            else // Interior bins
            {
                x_next[i + 1] += x[i] * n;
                x_next[i - 1] += x[i] * (1 - n);
            }
        }
        
            for (int j = 0; j < bins; j++)
            {
              //  cout << x_next[j] << " ";
            }
          //  cout << endl;

        
        for (int i = 0; i < bins; i++)
        {
            x[i] = x_next[i];
            x_next[i] = 0;
          //cout << x[i] << " ";
        }
        //cout << endl;
        

        for (int i = 0; i < bins; i++)
        {
            h->SetBinContent(i + 1, x[i]);
        }
        h->Draw();
        TLatex text;
        text.SetNDC();
        text.SetTextSize(0.04);
        text.DrawLatex(0.75, 0.92, Form("Time Step: %d", step));
        c->Modified();
        c->Update();
        gSystem->ProcessEvents();
        gSystem->Sleep(100); // Sleep for 100 milliseconds to slow down the animation  
        

        if (saved < snap && step + 1 >= round(saved * (double)t / (snap - 1)))
        {
            char filename[50];
            sprintf(filename, "diffusion_%d.png", saved);

            c->SaveAs(filename);
            saved++;
        }
        
    }
}