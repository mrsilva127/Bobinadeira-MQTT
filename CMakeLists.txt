idf_component_register(SRCS "BobinadeiraMQTT.c" "Bobinadeira.c" 
                       INCLUDE_DIRS "."
                       REQUIRES esp_mqtt esp_driver_gpio esp_wifi nvs_flash esp_http_server)