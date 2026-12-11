
void rand_walk()
{
    double dirc = 4; //forward, backward, left, right
   

    double steps = 1000;
    double x_current = 0;
    double y_current = 0;
    double x_next;
    double y_next;

    TCanvas *c = new TCanvas("c", "Random Walk", 800, 600);
    TGraph *g = new TGraph();
    // lable axes
    g->GetXaxis()->SetTitle("X");
    g->GetYaxis()->SetTitle("Y");

    for (int i = 0; i < steps; i++)
    {
        double n = gRandom->Rndm();
       // cout << "random number: " << n << endl;
         x_next = x_current;
        y_next = y_current;

        if (n < 1/dirc)
        {
            //cout << "move forward" << endl;
            x_next = x_current + 1;
    
            //cout << "current position: (" << x_current << ", " << y_current << ")" << endl;
        }
        else if (n < 2/dirc)
        {
            //cout << "move backward" << endl;
            x_next = x_current - 1;
            //cout << "current position: (" << x_current << ", " << y_current << ")" << endl;
            
        }
        else if (n < 3/dirc)
        {
            //cout << "move left" << endl;
            y_next = y_current + 1;
            //cout << "current position: (" << x_current << ", " << y_current << ")" << endl;

        }
        else
        {
            //cout << "move right" << endl;
            y_next = y_current - 1;
            //cout << "current position: (" << x_current << ", " << y_current << ")" << endl;
        }
        x_current = x_next;
        y_current = y_next;
        g->SetPoint(i, x_current, y_current);
    
    }
    g->Draw("ALP");
    //cout << "final position: (" << x_current << ", " << y_current << ")" << endl
}