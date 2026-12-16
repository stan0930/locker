idf_component_register(SRCS 
                        "main.c"
                        "./Int/Int_BDR6120.c"
                        "./Int/Int_WTN6170.c"
                        "./Int/Int_SC12B.c"
                        "./Int/Int_WS2812.c"
                        "./Int/int_FPM383.c"

                        "./App/App_main.c"
                        "./App/App_BLE.c"
                        # "./App/App_OTA.c"

                        "./Dri/Dri_NVS.c"
                        "./Dri/Dri_BLE.c"
                        "./Dri/Dri_WIFI.c"
    
                        INCLUDE_DIRS 
                        "."
                        "./Int"
                        "./Dri"
                        "./App"
                        
                       )   