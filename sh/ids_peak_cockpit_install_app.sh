#!/bin/bash

#IDS_DIR=/opt/ids-peak-with-ueyetl_2.18.1.0-132_amd64
IDS_DIR=/opt/ids-peak-with-ueyetl_2.19.0.0-260_amd64

#APP_DIR=~/.local/share/applications
APP_DIR=/usr/share/applications/; SUDO=sudo

${SUDO} cp ${IDS_DIR}/share/applications/*.desktop ${APP_DIR}

${SUDO} sed -i "s|Exec=ids_peak_cockpit|Exec=${IDS_DIR}/bin/ids_peak_cockpit|"                                       ${APP_DIR}/ids_peak_cockpit.desktop
${SUDO} sed -i "s|Icon=ids_peak_cockpit.svg|Icon=${IDS_DIR}/share/icons/hicolor/scalable/apps/ids_peak_cockpit.svg|" ${APP_DIR}/ids_peak_cockpit.desktop
${SUDO} sed -i "s|Exec=bash -c 'ids_deviceupdate --guf|Exec=bash -c '${IDS_DIR}/bin/ids_deviceupdate --guf|"         ${APP_DIR}/ids_deviceupdate.desktop
${SUDO} sed -i "s|Icon=ids-guf|Icon=${IDS_DIR}/share/icons/hicolor/scalable/apps/ids-guf.svg|"                       ${APP_DIR}/ids_deviceupdate.desktop

${SUDO} update-desktop-database ~/.local/share/applications/