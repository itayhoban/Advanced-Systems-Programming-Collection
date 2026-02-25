package com.example.myapplication;
import android.icu.text.DateFormat;
import android.os.Bundle;

import androidx.annotation.Nullable;
import androidx.appcompat.app.AppCompatActivity;
import androidx.lifecycle.ViewModelProvider;  // Import ViewModelProvider
import androidx.lifecycle.Observer;
import com.google.android.material.floatingactionbutton.FloatingActionButton;
import java.util.Date;

public class MainActivity extends AppCompatActivity {
    private SampleViewModel viewModel;

    @Override
    protected void onCreate(@Nullable Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        // Use ViewModelProvider to get the ViewModel
        viewModel = new ViewModelProvider(this).get(SampleViewModel.class);

        viewModel.getFoo().observe(this, new Observer<String>() {
            @Override
            public void onChanged(@Nullable final String foo) {
                getSupportActionBar().setTitle(foo);
            }
        });

        FloatingActionButton btnAdd = findViewById(R.id.btnAdd);
        btnAdd.setOnClickListener(view -> {
            String currentDateTime = DateFormat.getDateTimeInstance().format(new Date());
            viewModel.getFoo().setValue(currentDateTime);
        });
    }
}
