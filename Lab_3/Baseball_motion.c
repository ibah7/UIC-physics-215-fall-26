/*
Lab 3: baseball motion

1.) have trajectory of a baseball
2.) add drag force
3.) calculate range (x_max) of ball hit at 110
    mph (49.1744m/s) by using varying degree in 
    1 degree intervals.
    of ball hit at 110 mph in 25 mph headwind 
    and for tailwind.
5.) Find range for 120 mph & 100 mph, answer what
    is the relation between kenetic energy and
    maximum range

to do:
finished part B on the slides so now I need to 

*/

void Baseball_motion()
{
    // coding constants
    const int N = 200; // number of stepts
    double t_max = 20;  //aproximation not calculation
    double dt = t_max/(N-1); // time step for the differential form
    double m = 0.145; // mass of the baseball in kg
    double g = -9.8; //meters per second
    double B_2 = 0.5; // drag coefficient for air resistance
   
    // changing variables
    double y_o = 100; // initial position at time t = 0
    double x_o = 0; // initial position at time t = 0
    double speed_mph = 110; // initial speed in mph
    double wind_speed = 10;
    double v_wind = wind_speed * 0.44704; // wind speed in m/s (positive for headwind, negative for tailwind)
   
     // launch angle in degrees

    double theta_max = 90; // maximum launch angle in degrees
    double theta_min = 0; // minimum launch angle in degrees
    const int angle_num = theta_max - theta_min + 1; // number of different launch angles to graph
    double angles[angle_num];
    // saving max positions for each angle
    double x_max[angle_num];
    double x_max_tailwind[angle_num];
    double x_max_headwind[angle_num];

    // position arrays for later so I can reference out of loop
    double y[N];
    double x[N];
    int count_1;
    y[0] = y_o; // initialize the first y position with drag
    x[0] = x_o; // initialize the first x position with drag
    double x_farthest = x_max[0];
    double best_angle = angles[0];

    double y_tailwind[N];
    double x_tailwind[N];
    int count_2;
    y_tailwind[0] = y_o; // initialize the first y position with drag
    x_tailwind[0] = x_o; // initialize the first x position with drag
    double x_farthest_tailwind = x_max_tailwind[0];
    double best_angle_tailwind = angles[0];


    double y_headwind[N];
    double x_headwind[N];
    int count_3;
    y_headwind[0] = y_o; // initialize the first y position with drag
    x_headwind[0] = x_o; // initialize the first x position with drag
    double x_farthest_headwind = x_max_headwind[0];
    double best_angle_headwind = angles[0];

    // canvas for plotting
    //TCanvas *canvas_trajectory = new TCanvas("canvas_trajectory", "Trajectory", 300, 300);
    TCanvas *canvas_range = new TCanvas("canvas_range", "Range", 900, 300);
    canvas_range->Divide(3,1);
    int colors[] = {kRed, kBlue, kGreen+2, kMagenta, kCyan+1, kOrange+1, kViolet, kTeal+2, kPink+1, kGray+2, kAzure+2};


    
     for (int j = 0; j <= theta_max - theta_min; j++)
    {
        double theta_deg = theta_min + j; // launch angle in degrees
        angles[j] = theta_deg; // store the launch angle in degrees
        int color = colors[j % 11];

        //dependents
        double v_o = speed_mph * 0.44704; // meters per second
        double theta_rad = theta_deg * TMath::Pi() / 180; // launch angle in radians
        double v_x_o = v_o * cos(theta_rad); // initial x velocity
        double v_y_o = v_o * sin(theta_rad); // initial y velocity
        double v = v_o; // initial total velocity
        double b_2_m =0.0039+(0.0058/(1+exp((v-35)/5))); // drag coefficient for air resistance

     //velocities ---------------------------------------------------------------------

        // add the v for head/tail wind into velocity equations

        //variable C
        double v_y[N]; // array to store the y velocities at each time step
        double v_x[N]; // array to store the x velocities at each time step
        double V[N]; // array to store the total velocities at each time step
        double B2M[N]; // array to store the drag coefficient at each time step
        v_y[0] = v_y_o; // initialize the first y velocity
        v_x[0] = v_x_o; // initialize the first x velocity
        V[0] = v_o; // initialize the first total velocity
        B2M[0] = b_2_m; // initialize the first drag coefficient
        for (int i = 0; i < N-1; i++)
        {
            v = V[i];

            v_x[i+1] = v_x[i] - (b_2_m)*v_x[i]*v * dt; // update the x velocity using the differential form
            v_y[i+1] = v_y[i] + (g - (b_2_m)*v_y[i]*v) * dt; // update the y velocity using the differential form
            V[i+1] = sqrt(v_x[i+1]*v_x[i+1] + v_y[i+1]*v_y[i+1]); // update the total velocity
            B2M[i+1] = 0.0039+(0.0058/(1+exp((v-35)/5))); // update the drag coefficient
            // cout << "v_x[" << i+1 << "] = " << v_x[i+1] << ", v_y[" << i+1 << "] = " << v_y[i+1] << ", V[" << i+1 << "] = " << V[i+1] << endl;

        }

        double v_y_tailwind[N]; // array to store the y velocities at each time step
        double v_x_tailwind[N]; // array to store the x velocities at each time step
        double v_tailwind[N]; // array to store the total velocities at each time step
        double B2M_tailwind[N]; // array to store the drag coefficient at each time step
        v_y_tailwind[0] = v_y_o; // initialize the first y velocity
        v_x_tailwind[0] = v_x_o; // initialize the first x velocity
        v_tailwind[0] = v_o; // initialize the first total velocity
        B2M_tailwind[0] = b_2_m; // initialize the first drag coefficient
        for (int i = 0; i < N-1; i++)
        {
            v = v_tailwind[i];

            v_x_tailwind[i+1] = (v_x_tailwind[i]) - (b_2_m)*(v_x_tailwind[i]-v_wind)*v * dt; // update the x velocity using the differential form
            v_y_tailwind[i+1] = v_y_tailwind[i] + (g - (b_2_m)*v_y_tailwind[i]*v) * dt; // update the y velocity using the differential form
            v_tailwind[i+1] = sqrt(v_x_tailwind[i+1]*v_x_tailwind[i+1] + v_y_tailwind[i+1]*v_y_tailwind[i+1]); // update the total velocity
            B2M_tailwind[i+1] = 0.0039+(0.0058/(1+exp((v-35)/5))); // update the drag coefficient
            // cout << "v_x[" << i+1 << "] = " << v_x[i+1] << ", v_y[" << i+1 << "] = " << v_y[i+1] << ", v[" << i+1 << "] = " << v[i+1] << endl;

        }

        double v_y_headwind[N]; // array to store the y velocities at each time step
        double v_x_headwind[N]; // array to store the x velocities at each time step
        double v_headwind[N]; // array to store the total velocities at each time step
        double B2M_headwind[N]; // array to store the drag coefficient at each time step
        v_y_headwind[0] = v_y_o; // initialize the first y velocity
        v_x_headwind[0] = v_x_o; // initialize the first x velocity
        v_headwind[0] = v_o; // initialize the first total velocity
        B2M_headwind[0] = b_2_m; // initialize the first drag coefficient
        for (int i = 0; i < N-1; i++)
        {
            v = v_headwind[i];

            v_x_headwind[i+1] = (v_x_headwind[i]) - (b_2_m)*(v_x_headwind[i]+v_wind)*v * dt; // update the x velocity using the differential form
            v_y_headwind[i+1] = v_y_headwind[i] + (g - (b_2_m)*v_y_headwind[i]*v) * dt; // update the y velocity using the differential form
            v_headwind[i+1] = sqrt(v_x_headwind[i+1]*v_x_headwind[i+1] + v_y_headwind[i+1]*v_y_headwind[i+1]); // update the total velocity
            B2M_headwind[i+1] = 0.0039+(0.0058/(1+exp((v-35)/5))); // update the drag coefficient
            // cout << "v_x[" << i+1 << "] = " << v_x[i+1] << ", v_y[" << i+1 << "] = " << v_y[i+1] << ", v[" << i+1 << "] = " << v[i+1] << endl;

        }

        //constant C
        double v_y_const[N]; // array to store the y velocities at each time step
        double v_x_const[N]; // array to store the x velocities at each time step
        double v_const[N]; // array to store the total velocities at each time step
        v_y_const[0] = v_y_o; // initialize the first y velocity
        v_x_const[0] = v_x_o; // initialize the first x velocity
        v_const[0] = v_o; // initialize the first total velocity
        for (int i = 0; i < N-1; i++)
        {
            v_x_const[i+1] = v_x_const[i] - (B_2/m)*v_x_const[i]*v_const[i] * dt; // update the x velocity using the differential form
            v_y_const[i+1] = v_y_const[i] + (g - (B_2/m)*v_y_const[i]*v_const[i]) * dt; // update the y velocity using the differential form
            v_const[i+1] = sqrt(v_x_const[i+1]*v_x_const[i+1] + v_y_const[i+1]*v_y_const[i+1]); // update the total velocity
            // cout << "v_x[" << i+1 << "] = " << v_x[i+1] << ", v_y[" << i+1 << "] = " << v_y[i+1] << ", v[" << i+1 << "] = " << v[i+1] << endl;

        }

     //positions -------------------------------------------------------

        // X&Y position (with drag)
    
        for (int i = 0; i < N-1; i++)
        {
            y[i+1] = y[i] + v_y[i] * dt; // update the y position using the differential form
            x[i+1] = x[i] + v_x[i] * dt;
            count_1 = i+1;
            if (y[i+1] < 0) { break; }
        }
        x_max[j] = x[count_1];

       
        if (j > 0 && x_max[j] > x_farthest)
        {
            x_farthest = x_max[j];
            best_angle = angles[j];
        }
       cout << "No wind: x_max = " << x_farthest << ", best_angle = " << best_angle << endl;

      
        for (int i = 0; i < N-1; i++)
        {
            y_tailwind[i+1] = y_tailwind[i] + v_y_tailwind[i] * dt; // update the y position using the differential form
            x_tailwind[i+1] = x_tailwind[i] + v_x_tailwind[i] * dt;
            count_2 = i+1;
            if (y_tailwind[i+1] < 0) { break; }
        }
        x_max_tailwind[j] = x_tailwind[count_2];

       
        if (j > 0 && x_max_tailwind[j] > x_farthest_tailwind)
        {
            x_farthest_tailwind = x_max_tailwind[j];
            best_angle_tailwind = angles[j];
        }
       cout << "Tailwind: x_max = " << x_farthest_tailwind << ", best_angle_tailwind = " << best_angle_tailwind << endl;
       

        for (int i = 0; i < N-1; i++)
        {
            y_headwind[i+1] = y_headwind[i] + v_y_headwind[i] * dt; // update the y position using the differential form
            x_headwind[i+1] = x_headwind[i] + v_x_headwind[i] * dt;
            count_3 = i+1;
            if (y_headwind[i+1] < 0) { break; }
        }
        x_max_headwind[j] = x_headwind[count_3];

      
        if (j > 0 && x_max_headwind[j] > x_farthest_headwind)
        {
            x_farthest_headwind = x_max_headwind[j];
            best_angle_headwind = angles[j];
        }
        cout << "Headwind: x_max = " << x_farthest_headwind  << ", best_angle_headwind = " << best_angle_headwind << endl;

        // graphing the results--------------------------------------------------------------------

        /* test plotting trajectory code 

        //  Plot x vs y
        canvas_trajectory->cd();

        TGraph *graph = new TGraph(count_1, x, y);
        graph->SetLineStyle(20);
        graph->SetLineColor(color);
        graph->SetMarkerSize(1.5);
        graph->SetTitle("Position vs Time");

        if (j == 0)
        {
            graph->GetXaxis()->SetTitle("x (m)");
            graph->GetYaxis()->SetTitle("y (m)");
            graph->Draw("AL");
        }
        else
        {
            graph->Draw("L same");
        }
        */


    }

        TH2F *hist_x_max = new TH2F("hist_x_max", "Maximum x vs Launch Angle", angle_num, theta_min, theta_max, 1, 0, 300);
        TH2F *hist_x_max_tailwind = new TH2F("hist_x_max_tailwind", "Maximum x vs Launch Angle (Tailwind)", angle_num, theta_min, theta_max, 1, 0, 300);
        TH2F *hist_x_max_headwind = new TH2F("hist_x_max_headwind", "Maximum x vs Launch Angle (Headwind)", angle_num, theta_min, theta_max, 1, 0, 300);

        canvas_range->cd(1);
        TGraph *graph = new TGraph(angle_num, angles, x_max);

        graph->SetMarkerColor(kBlack);
        hist_x_max->SetMarkerStyle(20);
        hist_x_max->SetMarkerSize(3);
        hist_x_max->GetXaxis()->SetTitle("Launch Angle (degrees)");
        hist_x_max->GetYaxis()->SetTitle("Maximum x (m)");
        hist_x_max->Draw("P");
        graph-> Draw("same*");

        // Draw a vertical Line at the best angle
        TLine* Line = new TLine(best_angle, 0, best_angle, x_farthest);
        Line->SetLineColor(kRed);
        Line->SetLineStyle(2);
        Line->Draw("same");

        // draw horizontal Line at the maximum x value
        TLine* Line_max = new TLine(theta_min, x_farthest, theta_max, x_farthest);
        Line_max->SetLineColor(kRed);
        Line_max->SetLineStyle(2);
        Line_max->Draw("same");

        canvas_range->cd(2);
        TGraph *graph_tailwind = new TGraph(angle_num, angles, x_max_tailwind);

        graph_tailwind->SetMarkerColor(kBlue);
        hist_x_max_tailwind->SetMarkerStyle(20);
        hist_x_max_tailwind->SetMarkerSize(3);
        hist_x_max_tailwind->GetXaxis()->SetTitle("Launch Angle (degrees)");
        hist_x_max_tailwind->GetYaxis()->SetTitle("Maximum x (m)");
        hist_x_max_tailwind->Draw("P");
        graph_tailwind->Draw("same*");

        // Draw a vertical Line at the best angle
        TLine* Line_tailwind = new TLine(best_angle_tailwind, 0, best_angle_tailwind, x_farthest_tailwind);
        Line_tailwind->SetLineColor(kRed);  
        Line_tailwind->SetLineStyle(2);
        Line_tailwind->Draw("same");

        // draw horizontal Line at the maximum x value
        TLine* Line_max_tailwind = new TLine(theta_min, x_farthest_tailwind, theta_max, x_farthest_tailwind);
        Line_max_tailwind->SetLineColor(kRed);
        Line_max_tailwind->SetLineStyle(2);
        Line_max_tailwind->Draw("same");

        canvas_range->cd(3);
        TGraph *graph_headwind = new TGraph(angle_num, angles, x_max_headwind);
        graph_headwind->SetMarkerColor(kRed);
        hist_x_max_headwind->SetMarkerStyle(20);
        hist_x_max_headwind->SetMarkerSize(3);
        hist_x_max_headwind->GetXaxis()->SetTitle("Launch Angle (degrees)");
        hist_x_max_headwind->GetYaxis()->SetTitle("Maximum x (m)");
        hist_x_max_headwind->Draw("P");
        graph_headwind->Draw("same*");

        // Draw a vertical Line at the best angle
        TLine* Line_headwind = new TLine(best_angle_headwind, 0, best_angle_headwind, x_farthest_headwind);
        Line_headwind->SetLineColor(kRed);
        Line_headwind->SetLineStyle(2);
        Line_headwind->Draw("same");

        // draw horizontal Line at the maximum x value
        TLine* Line_max_headwind = new TLine(theta_min, x_farthest_headwind, theta_max, x_farthest_headwind);
        Line_max_headwind->SetLineColor(kRed);
        Line_max_headwind->SetLineStyle(2);
        Line_max_headwind->Draw("same");

    
}


