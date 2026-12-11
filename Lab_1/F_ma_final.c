
void F_ma_final()
{
    // coding constants
    const int N = 15; // number of stepts
    double t_max = 500;  //aproximation not calculation
    double dt = t_max/(N-1); // time step for the differential form
    double b = 0.001; //coefficient
    double m = 1.0; // mass of the object
    double y_o = 1000000; // initial position at time t = 0
    double g = -9.8; //meters per second
    double v_o = 20; // initial velocity at time t = 0
  
   
   
   // terminal velocity and characteristic time for the drag force
    double v_air[N]; // array to store the velocities at each time step
    double v_terminal = m * g / b; // terminal velocity
    double taou = m / b; // characteristic time for the drag force
    double F_net; // net force acting on the object
   
// getting data ---------------------------------------------------------------------
    
    // array to store the time at each time step
    double t[N]; 
    for (int i = 0; i < N; i++)
    {
        t[i] = i * dt; // initialize the time array
    }

    // air resisted velocities
     v_air[0] = v_o; // initialize the first velocity
    for (int i = 0; i < N-1; i++)
    {
         F_net = m * g + (-1.0)*b*v_air[i]; // update the net force based on the new velocity
        v_air[i+1] = v_air[i] + F_net/m * dt; // update the velocity using the differential form
       
    }

    // no air resistance velocities (for comparison)
    double v_no_air[N]; // array to store the velocities without air resistance
    v_no_air[0] = v_o; // initialize the first velocity
    for (int i = 0; i < N-1; i++)
    {
        v_no_air[i+1] = v_no_air[i] + g * dt; // update the velocity using the differential form without air resistance
    }
    
    
    // position array for air resisted motion
    double y[N]; // array to store the positions at each time step
    
    y[0] = y_o; // initialize the first position

    for (int i = 0; i < N-1; i++)
    {
        y[i+1] = y[i] + v_air[i]*dt; // update the position using the new velocity
    }

    // position array for no air resistance motion
    double y_no_air[N]; // array to store the positions without air resistance
    y_no_air[0] = y_o; // initialize the first position
    for (int i = 0; i < N-1; i++)
    {
        y_no_air[i+1] = y_no_air[i] + v_no_air[i]*dt; // update the position using the new velocity
        //if (y_no_air[i+1] < 0) { break;} 
    }
  
// graphing ----------------------------------------------------------------------------------------
   
    
  
    //TCanvas *graph1 = new TCanvas("graph1", "drag Position vs Time", 800, 400);
    TCanvas *graph1 = new TCanvas("graph1", "drag Position and Velocity vs Time", 800, 400);
    graph1->Divide(2,1); // divide the canvas into two parts for position and velocity graphs

    graph1->cd(1); // position
    gPad->SetLeftMargin(0.15);

    // graph air resisted position vs time aproximation
    TGraph *graph = new TGraph(N, t, y); // t and y are arrays of size 
    graph->SetMarkerStyle(20);
    graph->SetMarkerColor(kBlue);
    graph->Draw("AP");
    graph->SetMarkerSize(1.5);
    graph->SetTitle("Position vs Time");

    // graph air resisted position vs time exact solution

    // equation is y(t) = v_terminal * t + (v_air[0] - v_terminal) * taou * (1 - exp(-t/taou)) + y_o
    TF1 *graph_exact = new TF1("graph_exact", "[0]*x + ([3]-[0])*([4])*(1-exp(-x/[4]))+[5]", 0, t_max);
    graph_exact->SetParameters(v_terminal, g, b, v_air[0], taou, y_o);
    graph_exact->SetMarkerStyle(20);
    graph_exact->SetLineColor(kBlue);
    graph_exact->Draw("L same");
   

    // graph no air resistance position vs time aproximation
    TGraph *graph_no_air = new TGraph(N, t, y_no_air); // t and y_no_air are arrays of size N
    graph_no_air->SetMarkerStyle(20);
    graph_no_air->SetMarkerColor(kOrange);
    graph_no_air->Draw("P same");


    // graph no air resistance position vs time exact solution

    // equation is y(t) = 1/2 * g * t^2 + v_no_air[0] * t + y_o
    TF1 *graph_no_air_exact = new TF1("graph_no_air_exact", "0.5*[0]*x*x + [1]*x + [2]", 0, t_max);
    graph_no_air_exact->SetParameters(g, v_no_air[0], y_o);
    graph_no_air_exact->SetMarkerStyle(20);
    graph_no_air_exact->SetLineColor(kOrange);
    graph_no_air_exact->Draw("L same");
   
     // legend for the position graph
    TLegend *Position_key = new TLegend(0.6, 0.6, 0.9, 0.9);
    Position_key->AddEntry(graph, "Air Resisted Position", "p");
    Position_key->AddEntry(graph_exact, "Exact Air Resisted Position", "l");
    Position_key->AddEntry(graph_no_air, "No Air Resistance Position", "p");
    Position_key->AddEntry(graph_no_air_exact, "Exact No Air Resistance Position", "l");
    Position_key->Draw();

    // label axes for the position graph
    graph->GetXaxis()->SetTitle("Time (s)");
    graph->GetYaxis()->SetTitle("Position (m)");

    graph1->cd(2); // velocity
    gPad->SetLeftMargin(0.15);
   
    //graph the air resisted velocity vs time
    TGraph *graph_v = new TGraph(N, t, v_air); // t and v_air are arrays of size N
    graph_v->SetMarkerStyle(20);
    graph_v->SetMarkerColor(kBlue);
    graph_v->Draw("AP");
    graph_v->SetMarkerSize(1.5);
    graph_v->SetTitle("Velocity vs Time");

    // graph exact air resisted velocity vs time

    // equation is v(t) = v_o * exp(-t/taou) + v_terminal * (1 - exp(-t/taou))
    TF1 *graph_v_exact = new TF1("graph_v_exact", "[1]*exp(-x/[2]) + [0]*(1-exp(-x/[2]))", 0, t_max);
    graph_v_exact->SetParameters(v_terminal, v_o, taou);
    graph_v_exact->SetMarkerStyle(20);
    graph_v_exact->SetLineColor(kBlue);
    graph_v_exact->Draw("L same");



    // graph the no air resistance velocity vs time
    TGraph *graph_v_no_air = new TGraph(N, t, v_no_air); // t and v_no_air are arrays of size N
    graph_v_no_air->SetMarkerStyle(20);
    graph_v_no_air->SetMarkerColor(kOrange);
    graph_v_no_air->Draw("P same");
   

    // graph exact no air resistance velocity vs time

    // equation is v(t) = v_no_air[0] + g * t
    TF1 *graph_v_no_air_exact = new TF1("graph_v_no_air_exact", "[0] + [1]*x", 0, t_max);
    graph_v_no_air_exact->SetParameters(v_no_air[0], g);
    graph_v_no_air_exact->SetMarkerStyle(20);
    graph_v_no_air_exact->SetLineColor(kOrange);
    graph_v_no_air_exact->Draw("L same");
    
    // legend for the velocity graph
    TLegend *Velocity_key = new TLegend(0.6, 0.6, 0.9, 0.9);
    Velocity_key->AddEntry(graph_v, "Air Resisted Velocity", "p");
    Velocity_key->AddEntry(graph_v_exact, "Exact Air Resisted Velocity", "l");
    Velocity_key->AddEntry(graph_v_no_air, "No Air Resistance Velocity", "p");
    Velocity_key->AddEntry(graph_v_no_air_exact, "Exact No Air Resistance Velocity", "l");
    Velocity_key->Draw();

    // label axes for the velocity graph
    graph_v->GetXaxis()->SetTitle("Time (s)");
    graph_v->GetYaxis()->SetTitle("Velocity (m/s)");

    
}

