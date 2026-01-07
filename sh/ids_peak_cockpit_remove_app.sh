#!/bin/bash

rm ~/.local/share/applications/ids_peak_cockpit.desktop
rm ~/.local/share/applications/ids_deviceupdate.desktop
update-desktop-database ~/.local/share/applications

sudo rm /usr/share/applications/ids_peak_cockpit.desktop
sudo rm /usr/share/applications/ids_deviceupdate.desktop
sudo update-desktop-database