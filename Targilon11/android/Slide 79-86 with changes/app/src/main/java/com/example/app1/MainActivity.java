package com.example.app1;
import android.widget.TextView;
import android.app.Activity;
import android.os.Bundle;
import android.graphics.Color;
import android.widget.LinearLayout;

public class MainActivity extends Activity {

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);
        TextView textView = new TextView(this);
        textView.setText(getGreetingMessage());
        textView.setTextSize(24);
        textView.setTextColor(Color.WHITE);
        LinearLayout rootLayout = findViewById(R.id.root_layout);
        rootLayout.setBackgroundColor(Color.parseColor("#3F51B5"));
        rootLayout.addView(textView);
    }

    private String getGreetingMessage() {
        int hour = java.util.Calendar.getInstance().get(java.util.Calendar.HOUR_OF_DAY);
        if (hour < 12) {
            return "Good Morning!";
        } else if (hour < 18) {
            return "Good Afternoon!";
        } else {
            return "Good Evening!";
        }
    }
}
