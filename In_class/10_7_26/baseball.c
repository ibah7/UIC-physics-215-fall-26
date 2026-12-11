/*
1) start with b_2/m vs v
2) changing C (b_2_M eq)
3) add refence for constant b_2/m
4) as wind (velocity addition)
5) add legentd

*/

{
     // coding constants
    const int N = 200; // number of stepts
    double t_max = 20;  //aproximation not calculation
    double dt = t_max/(N-1); // time step for the differential form
    //double b = 0.1; //coefficient
    double m = 50; // mass of the object
    double g = -9.8; //meters per second
    double B_2 = 0.5; // drag coefficient for air resistance
   
    // changing variables
    double y_o = 100; // initial position at time t = 0
    double x_o = 0; // initial position at time t = 0
    double speed_Kph = 72; // initial speed in km/h
    double wind_speed = 10; // wind speed in m/s (positive for headwind, negative for tailwind)
   
     // launch angle in degrees
    const int graph_num = 1; // number of different launch angles to graph

     double O_deg = 0;
    
    //dependents
    double v_o = speed_Kph / 3.6; // meters per second
    double O_rad = O_deg * TMath::Pi() / 180; // launch angle in radians
    double v_x_o = v_o * cos(O_rad); // initial x velocity
    double v_y_o = v_o * sin(O_rad); // initial y velocity
    double v=v_o; // initial total velocity
    double b_2_m =0.0039+(0.0058/(1+exp((v-35)/5))); // drag coefficient for air resistance


//velocities ----------------------------------------------

    //variable C
    double v_y_drag[N]; // array to store the y velocities at each time step
    double v_x_drag[N]; // array to store the x velocities at each time step
    double v_drag[N]; // array to store the total velocities at each time step
    double B2M[N]; // array to store the drag coefficient at each time step
    v_y_drag[0] = v_y_o; // initialize the first y velocity
    v_x_drag[0] = v_x_o; // initialize the first x velocity
    v_drag[0] = v_o; // initialize the first total velocity
    B2M[0] = b_2_m; // initialize the first drag coefficient
    for (int i = 0; i < N-1; i++)
    {
        v = v_drag[i];

        v_x_drag[i+1] = v_x_drag[i] - (b_2_m)*v_x_drag[i]*v * dt; // update the x velocity using the differential form
        v_y_drag[i+1] = v_y_drag[i] + (g - (b_2_m)*v_y_drag[i]*v) * dt; // update the y velocity using the differential form
        v_drag[i+1] = sqrt(v_x_drag[i+1]*v_x_drag[i+1] + v_y_drag[i+1]*v_y_drag[i+1]); // update the total velocity
        B2M[i+1] = 0.0039+(0.0058/(1+exp((v-35)/5))); // update the drag coefficient
        // cout << "v_x_drag[" << i+1 << "] = " << v_x_drag[i+1] << ", v_y_drag[" << i+1 << "] = " << v_y_drag[i+1] << ", v_drag[" << i+1 << "] = " << v_drag[i+1] << endl;

    }

    double v_y_drag_tailwind[N]; // array to store the y velocities at each time step
    double v_x_drag_tailwind[N]; // array to store the x velocities at each time step
    double v_drag_tailwind[N]; // array to store the total velocities at each time step
    double B2M_tailwind[N]; // array to store the drag coefficient at each time step
    v_y_drag_tailwind[0] = v_y_o; // initialize the first y velocity
    v_x_drag_tailwind[0] = v_x_o; // initialize the first x velocity
    v_drag_tailwind[0] = v_o; // initialize the first total velocity
    B2M_tailwind[0] = b_2_m; // initialize the first drag coefficient
    for (int i = 0; i < N-1; i++)
    {
        v = v_drag_tailwind[i];

        v_x_drag_tailwind[i+1] = v_x_drag_tailwind[i] - (b_2_m)*v_x_drag_tailwind[i]*v * dt; // update the x velocity using the differential form
        v_y_drag_tailwind[i+1] = v_y_drag_tailwind[i] + (g - (b_2_m)*v_y_drag_tailwind[i]*v) * dt; // update the y velocity using the differential form
        v_drag_tailwind[i+1] = sqrt(v_x_drag_tailwind[i+1]*v_x_drag_tailwind[i+1] + v_y_drag_tailwind[i+1]*v_y_drag_tailwind[i+1]); // update the total velocity
        B2M_tailwind[i+1] = 0.0039+(0.0058/(1+exp((v-35)/5))); // update the drag coefficient
        // cout << "v_x_drag[" << i+1 << "] = " << v_x_drag[i+1] << ", v_y_drag[" << i+1 << "] = " << v_y_drag[i+1] << ", v_drag[" << i+1 << "] = " << v_drag[i+1] << endl;

    }

    double v_y_drag_headwind[N]; // array to store the y velocities at each time step
    double v_x_drag_headwind[N]; // array to store the x velocities at each time step
    double v_drag_headwind[N]; // array to store the total velocities at each time step
    double B2M_headwind[N]; // array to store the drag coefficient at each time step
    v_y_drag_headwind[0] = v_y_o; // initialize the first y velocity
    v_x_drag_headwind[0] = v_x_o; // initialize the first x velocity
    v_drag_headwind[0] = v_o; // initialize the first total velocity
    B2M_headwind[0] = b_2_m; // initialize the first drag coefficient
    for (int i = 0; i < N-1; i++)
    {
        v = v_drag_headwind[i];

        v_x_drag_headwind[i+1] = v_x_drag_headwind[i] - (b_2_m)*v_x_drag_headwind[i]*v * dt; // update the x velocity using the differential form
        v_y_drag_headwind[i+1] = v_y_drag_headwind[i] + (g - (b_2_m)*v_y_drag_headwind[i]*v) * dt; // update the y velocity using the differential form
        v_drag_headwind[i+1] = sqrt(v_x_drag_headwind[i+1]*v_x_drag_headwind[i+1] + v_y_drag_headwind[i+1]*v_y_drag_headwind[i+1]); // update the total velocity
        B2M_headwind[i+1] = 0.0039+(0.0058/(1+exp((v-35)/5))); // update the drag coefficient
        // cout << "v_x_drag[" << i+1 << "] = " << v_x_drag[i+1] << ", v_y_drag[" << i+1 << "] = " << v_y_drag[i+1] << ", v_drag[" << i+1 << "] = " << v_drag[i+1] << endl;

    }

    //constant C
    double v_y_drag_const[N]; // array to store the y velocities at each time step
    double v_x_drag_const[N]; // array to store the x velocities at each time step
    double v_drag_const[N]; // array to store the total velocities at each time step
    v_y_drag_const[0] = v_y_o; // initialize the first y velocity
    v_x_drag_const[0] = v_x_o; // initialize the first x velocity
    v_drag_const[0] = v_o; // initialize the first total velocity
    for (int i = 0; i < N-1; i++)
    {
        v_x_drag_const[i+1] = v_x_drag_const[i] - (B_2/m)*v_x_drag_const[i]*v_drag_const[i] * dt; // update the x velocity using the differential form
        v_y_drag_const[i+1] = v_y_drag_const[i] + (g - (B_2/m)*v_y_drag_const[i]*v_drag_const[i]) * dt; // update the y velocity using the differential form
        v_drag_const[i+1] = sqrt(v_x_drag_const[i+1]*v_x_drag_const[i+1] + v_y_drag_const[i+1]*v_y_drag_const[i+1]); // update the total velocity
        // cout << "v_x_drag[" << i+1 << "] = " << v_x_drag[i+1] << ", v_y_drag[" << i+1 << "] = " << v_y_drag[i+1] << ", v_drag[" << i+1 << "] = " << v_drag[i+1] << endl;

    }

    


    
//positions ----------------------------------------------

   
    // X&Y position (with drag)
    double y_drag[N];
    double x_drag[N];
    int count_1;
    y_drag[0] = y_o; // initialize the first y position with drag
    x_drag[0] = x_o; // initialize the first x position with drag
    for (int i = 0; i < N-1; i++)
    {
        y_drag[i+1] = y_drag[i] + v_y_drag[i] * dt; // update the y position using the differential form
        x_drag[i+1] = x_drag[i] + v_x_drag[i] * dt;
        count_1 = i+1;
        if (y_drag[i+1] < 0) { break; }
    }

    double y_drag_tailwind[N];
    double x_drag_tailwind[N];
    int count_1_1;
    y_drag_tailwind[0] = y_o; // initialize the first y position with drag
    x_drag_tailwind[0] = x_o; // initialize the first x position with drag
    for (int i = 0; i < N-1; i++)
    {
        y_drag_tailwind[i+1] = y_drag_tailwind[i] + v_y_drag_tailwind[i] * dt; // update the y position using the differential form
        x_drag_tailwind[i+1] = x_drag_tailwind[i] + v_x_drag_tailwind[i] * dt;
        count_1_1 = i+1;
        if (y_drag_tailwind[i+1] < 0) { break; }
    }

    double y_drag_headwind[N];
    double x_drag_headwind[N];
    int count_1_2;
    y_drag_headwind[0] = y_o; // initialize the first y position with drag
    x_drag_headwind[0] = x_o; // initialize the first x position with drag
    for (int i = 0; i < N-1; i++)
    {
        y_drag_headwind[i+1] = y_drag_headwind[i] + v_y_drag_headwind[i] * dt; // update the y position using the differential form
        x_drag_headwind[i+1] = x_drag_headwind[i] + v_x_drag_headwind[i] * dt;
        count_1_2 = i+1;
        if (y_drag_headwind[i+1] < 0) { break; }
    }

    double y_drag_const[N];
    double x_drag_const[N];
    int count_2;
    y_drag_const[0] = y_o; // initialize the first y position with drag
    x_drag_const[0] = x_o; // initialize the first x position with drag
    for (int i = 0; i < N-1; i++)
    {
        y_drag_const[i+1] = y_drag_const[i] + v_y_drag_const[i] * dt; // update the y position using the differential form
        x_drag_const[i+1] = x_drag_const[i] + v_x_drag_const[i] * dt;
        count_2 = i+1;
        if (y_drag_const[i+1] < 0) { break; }
    }




// graphs ---------------------------------------------------------------------

/* not drag, just wanna check it works

    TCanvas *canvas_trajectory1 = new TCanvas("canvas_trajectory1", "Trajectory", 600, 600);
    canvas_trajectory1->cd();

    TGraph *graph = new TGraph(count_1, x, y);
    graph->SetLineStyle(20);
    graph->SetLineColor(kRed);
    graph->SetMarkerSize(1.5);
    graph->SetTitle("X vs Y");
    graph->GetXaxis()->SetTitle("x (m)");
    graph->GetYaxis()->SetTitle("y (m)");
    graph->Draw("AL");
*/
    TCanvas *canvas_trajectory2 = new TCanvas("canvas_trajectory2", "Trajectory", 600, 600);
    canvas_trajectory2->cd();
    TGraph *graph_var = new TGraph(count_2, x_drag, y_drag);
    graph_var->SetLineStyle(20);
    graph_var->SetLineColor(kBlack);
    graph_var->SetMarkerSize(1.5);
    graph_var->SetTitle("X vs Y (with drag)");
    graph_var->GetXaxis()->SetTitle("x (m)");
    graph_var->GetYaxis()->SetTitle("y (m)");
    graph_var->Draw("AL");

    //tailwind
    TGraph *graph_var_tailwind = new TGraph(count_2, x_drag_tailwind, y_drag_tailwind);
    graph_var_tailwind->SetLineStyle(20);
    graph_var_tailwind->SetLineColor(kBlue);
    graph_var_tailwind->SetMarkerSize(1.5);
    graph_var_tailwind->Draw("L same");

    //headwind
    TGraph *graph_var_headwind = new TGraph(count_1_1, x_drag_headwind, y_drag_headwind);
    graph_var_headwind->SetLineStyle(20);
    graph_var_headwind->SetLineColor(kRed);
    graph_var_headwind->SetMarkerSize(1.5);
    graph_var_headwind->Draw("L same");


   /*

    constant b_2/m for reference

    TGraph *graph_const = new TGraph(count_2, x_drag_const, y_drag_const);
    graph_const->SetLineStyle(20);
    graph_const->SetLineColor(kBlue);
    graph_const->SetMarkerSize(1.5);
    graph_const->Draw("L same");
    */

    // B_2/m vs v graphs

    //no wind
    TCanvas *canvas_trajectory3 = new TCanvas("canvas_trajectory3", "b_2_m vs v", 600, 600);
    canvas_trajectory3->cd();
    TF1 *graph_drag = new TF1("graph_drag", "0.0039+(0.0058/(1+exp((x-35)/5)))", 0, 100);
    graph_drag->GetXaxis()->SetTitle("v (m/s)");
    graph_drag->GetYaxis()->SetTitle("b_2/m");
    graph_drag->SetTitle("b_2/m vs v");
    graph_drag->SetLineStyle(20);
    graph_drag->SetLineColor(kBlack);
    graph_drag->SetMarkerSize(1.5);
    graph_drag->Draw("AL");

   //headwind
    TF1 *graph_headwind = new TF1("graph_headwind", "0.0039+(0.0058/(1+exp(((x-[0])-35)/5)))", 0, 100);
    graph_headwind->SetParameter(0,wind_speed); // set the parameter for headwind
    graph_headwind->SetLineStyle(20);
    graph_headwind->SetLineColor(kBlue);
    graph_headwind->SetMarkerSize(1.5);
    graph_headwind->Draw("L same");

   
    // tailwind
    TF1 *graph_tailwind = new TF1("graph_tailwind", "0.0039+(0.0058/(1+exp(((x+[0])-35)/5)))", 0, 100);
    graph_tailwind->SetParameter(0,wind_speed); // set the parameter for tailwind
    graph_tailwind->SetLineStyle(20);
    graph_tailwind->SetLineColor(kRed);
    graph_tailwind->SetMarkerSize(1.5);
    graph_tailwind->Draw("L same");

        

}