

/*

goal: 
1) change v to differential form using g so that v_y[t+dt] = v_y[t] + g*dt
2) update the position using the new velocity: y[t+dt] = y[t] + v_y[t+dt]*dt

*/

void F_ma()
{
    // Initial values
    const int N = 15; // number of stepts
    double h=10000;
    double v[N]; // array to store the velocities at each time step
    v[0] = 0; // initialize the first velocity
    double g = -9.8; //meters per second
    double t_max = 50;  //aproximation not calculation
    double dt = t_max/(N-1); // time step for the differential form

    
    // array to store the time at each time step
    double t[N]; 
    for (int i = 0; i < N; i++)
    {
        t[i] = i * dt; // initialize the time array
    }

    // store velocities in array
    for (int i = 1; i < N-1; i++)
    {
        v[i+1] = v[i] + g*dt; // update the velocity using the differential form
    }
    
    // Update the position using the new velocity
    double y[N]; // array to store the positions at each time step
    y[0] = h; // initialize the first position
    for (int i = 0; i < N-1; i++)
    {
        y[i+1] = y[i] + v[i+1]*dt; // update the position using the new velocity
        if (y[i+1] < 0) break; // stop updating if the position goes below the ground
        cout << "y[" << i+1 << "] = " << y[i+1] << endl;
    }

    //exact position using the formula
    double y_exact[N]; // array to store the exact positions at each time step
    for (int i = 0; i < N; i++)
    {
        y_exact[i] = 0.5 * g * t[i] * t[i] + v[0] * t[i] + h; // calculate the exact position using the formula
    }

    //split canvas in two parts for position and velocity graphs
    TCanvas *canvas = new TCanvas("canvas", "Position and Velocity vs Time", 800, 400);
    canvas->Divide(2,1); // divide the canvas into two parts

    // graph the position_aproximation vs time
    canvas->cd(1); // switch to the left part of the canvas
    TGraph *graph = new TGraph(N, t, y); // t and y are arrays of size N
    graph->SetMarkerStyle(20);
    graph->SetMarkerColor(kBlue);
    graph->SetLineColor(kRed);
    graph->Draw("ALP");
    graph->SetMarkerSize(1.5);

    // graph 1/2 * g * t^2 + v[0] * t + h vs time

    TGraph *graph_exact = new TGraph(N, t, y_exact); // t and y_exact are arrays of size N
    graph_exact->SetMarkerStyle(20);
    graph_exact->SetMarkerColor(kMagenta);
    graph_exact->SetLineColor(kMagenta);
    graph_exact->Draw("ALP");

    //graph the velocity vs time
    canvas->cd(2); // switch to the right part of the canvas
    TGraph *graph_v = new TGraph(N, t, v); // t and v are arrays of size N
    graph_v->SetMarkerStyle(20);
    graph_v->SetMarkerColor(kGreen);
    graph_v->SetLineColor(kRed);
    graph_v->Draw("ALP");
    graph_v->SetMarkerSize(1.5);
}
    


/*  

    if (det > 0)
    {
        //double x_1 = (-b + sqrt(det)) / (2*a);
        //double x_2 = (-b - sqrt(det)) / (2*a);
         cout << "your roots are " << x_1 << " and " << x_2 <<endl; // works up till here 
    }
    else 
    {
        cout << "invalid function";
        return 0;
    }
    
        //TF1* Quadratic= new TF1("Quadratic", "[0]*x*x + [1]*x + [2]");
        //Quadratic->SetRange(0, t_max); // set the range of the graph
        //Quadratic->SetParameters(a, b, c); // set the coefficients for the quadratic function
        //Quadratic->Draw();
        TLine* line = new TLine(0, 0, t_max, 0); // draw a line from (0,0) to (t_max,0)
        line->Draw("same");


        // left end point is positive y, right end point is negative y
        // get end points, take average x value then find y(average_x)
        // if y (average_x)) is close to 0, then the average_x is the approximate time when the object lands
        // if the y value is not close to 0, then if y(average_x) is positive,
         move the left end point to the average_x, if negative, move the right end point to the average_x



    double t_high= 0; //start of the interval for the squeeze method, will change
    double t_low = t_max; // end of the interval for the squeeze method, will change
    double t_mid = (t_high + t_low)/2.0; // midpoint of the interval for the squeeze method
    double y_mid = getY(t_mid, h, v, g); // height at the first midpoint of the interval

        TMarker* solutionMarker = new TMarker();
    solutionMarker->SetMarkerStyle(29);
    solutionMarker->SetMarkerSize(1.5);
    solutionMarker->SetMarkerColor(kGreen+2);
     // KEY / LEGEND
    TLegend* legend = new TLegend(0.55, 0.15, 0.85, 0.35);

    legend->AddEntry(Quadratic, "my function", "l");

    TMarker* graphKey = new TMarker(0, 0, 21);
    graphKey->SetMarkerColor(kBlue);
    legend->AddEntry(graphKey, "my graph", "p");

    legend->AddEntry(solutionMarker, "my solution", "p");

    legend->Draw();

    // plot the first midpoint
    TMarker* marker1 = new TMarker(t_mid, y_mid, 21);
    marker1->SetMarkerColor(kRed);
    marker1->Draw("same");
    TLine* line1 = new TLine(t_mid, y_mid, t_mid, 0);
    line1->SetLineColor(kRed);
    line1->Draw("same");


    // code my be drawing under graph
    while (true)
    {
        t_mid = (t_high + t_low)/2.0; // updates
        y_mid = getY(t_mid, h, v, g); // updates

        if (y_mid > -h*0.01 && y_mid < h* 0.01)
        {
            // the object is close to the ground

            solutionMarker->SetX(t_mid);
            solutionMarker->SetY(y_mid);
            solutionMarker->Draw("same");

            cout << "The object lands at approximately "
                 << t_mid << " seconds" << endl;

            break;

        }
        else 
        {
            if (y_mid > 0)
            {
                // replace top of the interval
                t_high = t_mid; // move the high end of the interval to the midpoint
                TMarker* marker2 = new TMarker(t_high, y_mid, 21);
                marker2->SetMarkerColor(kBlue);
                marker2->Draw("same");
                TLine* line2 = new TLine(t_high, y_mid, t_high, 0);
                line2->SetLineColor(kBlue);
                line2->Draw("same");
            }
            else
            {
                // replace bottom of the interval with the midpoint of the current interval
                t_low = t_mid; // move the low end of the interval to the midpoint
                TMarker* marker3 = new TMarker(t_low, y_mid, 21);
                marker3->SetMarkerColor(kBlue);
                marker3->Draw("same");
                TLine* line3 = new TLine(t_low, y_mid, t_low, 0);
                line3->SetLineColor(kBlue);
                line3->Draw("same");
            }
        
        }

        // works (kind of). Need to keep all my points and not loose old points 
        
    

    }


*/