#!/bin/env sh

export FTP_PASSWORD=$(cat /run/secrets/SC_FTP_PWD)

set -eu # Stop the script if we command failed

echo "[+] Changing password for user"
echo "wordpress:$FTP_PASSWORD" | chpasswd

echo "[+] Fixing permissions on the WordPress volume"
chown -R wordpress:wordpress /srv/ftp
chmod -R u+rw /srv/ftp

echo "[+] Launching vsftpd"
vsftpd /etc/vsftpd.conf
