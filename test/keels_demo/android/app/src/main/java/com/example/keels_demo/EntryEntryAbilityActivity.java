package com.example.keels_demo;

import android.os.Bundle;
import android.util.Log;

import ohos.stage.ability.adapter.StageActivity;


public class EntryEntryAbilityActivity extends StageActivity {
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        Log.e("HiHelloWorld", "EntryEntryAbilityActivity");

        setInstanceName("com.example.keels_demo:entry:EntryAbility:");
        super.onCreate(savedInstanceState);
    }
}
