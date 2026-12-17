#ifndef M5SPOT_CONFIG_H
#define M5SPOT_CONFIG_H

/*
 * M5Spot version
 */
const char *M5S_VERSION = "2.0";


/*
 * WiFi access points list
 */
#include "secrets.h"

const APlist_t AP_LIST[] = {
        {WIFI_SSID, WIFI_PASS}
};

/*
 * Spotify settings
 *
 * Don't forget to declare the URI
 * (see SPTF_REDIRECT_URI below) as the Redirect URI in your Spotify App settings
 * See https://developer.spotify.com/dashboard/applications
 */
const char SPTF_CLIENT_ID[] = SPTF_ID;
const char SPTF_CLIENT_SECRET[] = SPTF_SECRET;
// Spotify no longer accepts plain-http hostnames such as http://m5spot.local.
// Register this loopback URI in the Spotify dashboard; after authorising, the
// browser lands on 127.0.0.1 (which fails): replace 127.0.0.1 with the M5Spot
// IP shown on screen and press Enter.
//const char SPTF_REDIRECT_URI[] = "http://127.0.0.1:8888/callback/";
const char SPTF_REDIRECT_URI[] = "http://192.168.1.14:8888/callback/";
const uint16_t SPTF_POLLING_DELAY = 5000;

#endif // M5SPOT_CONFIG_H
