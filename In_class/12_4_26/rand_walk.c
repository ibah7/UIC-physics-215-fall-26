#include "TLatex.h"
void rand_walk()
{
    double dirc = 4; //forward, backward, left, right
    double bound = 10; // start from 0,0 you are bound dist from edge in all all dir

    double steps = 1000;
    double x_current = 0;
    double y_current = 0;
    double x_next;
    double y_next;
    double step_amount =0;
    double last_dir = 0; // 1-north 2-east 3-south 4-west
    // won't go back the same way you came from

    TCanvas *c = new TCanvas("c", "Random Walk", 800, 600);
    //set x and y to +/- bounds
     
    TGraph *g = new TGraph();
    g->GetXaxis()->SetTitle("X");
    g->GetYaxis()->SetTitle("Y");
    g->GetXaxis()->SetLimits(-bound, bound);
    g->SetMinimum(-1 *bound);
    g->SetMaximum(bound);

   

    for (int i = 0; i < steps; i++)
    {
         if ( x_current == bound || x_current == -1* bound || y_current == bound || y_current == -1* bound)
        {
            break;
        }
        else
        {
            double n = gRandom->Rndm();
        // cout << "random number: " << n << endl;
            x_next = x_current;
            y_next = y_current;
            step_amount= step_amount + 1; //track new step

            if (n < 1/dirc && !(last_dir == 2)  )
            {
                //cout << "move forward" << endl;
                x_next = x_current + 1;
                last_dir = 2;
        
                //cout << "current position: (" << x_current << ", " << y_current << ")" << endl;
            }
            else if (n < 2/dirc && !(last_dir == 4))
            {
                //cout << "move backward" << endl;
                x_next = x_current - 1;
                //cout << "current position: (" << x_current << ", " << y_current << ")" << endl;
                last_dir = 4;
                
            }
            else if (n < 3/dirc && !(last_dir == 1))
            {
                //cout << "move left" << endl;
                y_next = y_current + 1;
                //cout << "current position: (" << x_current << ", " << y_current << ")" << endl;
                last_dir = 1;

            }
            else if(n < 4/dirc && !(last_dir == 3))
            {
                //cout << "move right" << endl;
                y_next = y_current - 1;
                //cout << "current position: (" << x_current << ", " << y_current << ")" << endl;
                last_dir = 3;
            }
            else 
            {
                // tried moving backward, try new number
                step_amount= step_amount -1; // undo
            }
            x_current = x_next;
            y_current = y_next;
            g->SetPoint(i, x_current, y_current);
        
        }
    }

 
    cout << step_amount;
    g->Draw("ALP");
    TGraph *z = new TGraph();
       z->SetPoint(1,x_current, y_current);
    z->SetMarkerColor(kGreen);
    z->SetMarkerStyle(20);
    z->SetMarkerSize(5);
    z->Draw("P same");
    //cout << "final position: (" << x_current << ", " << y_current << ")" << endl

    TLatex *Tot_step = new TLatex();
    Tot_step->SetNDC();
    Tot_step->SetTextSize(0.035);
    Tot_step->DrawLatex(0.72, 0.90, Form(" total step: %.0f", step_amount));
    c->Update();
}