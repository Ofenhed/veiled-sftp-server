This program wraps the OpenBSD `sftp-server` with a veiled file system. This is
intended to allow a backup service to ssh as root to an OpenBSD server, with a
predetermined set of files inaccessible to the backup user, while also asking
the kernel to make sure that all file actions are read only.

This is intended to be installed using `/root/.ssh/authorized_keys` as such:
```
command="/usr/libexec/backup-sftp-server -R",no-agent-forwarding,no-port-forwarding,no-pty,no-user-rc,no-X11-forwarding sk-ecdsa-sha2-nistp256@openssh.com <some SSH public key> backup-service
```

To create a set of paths that are unavailable to the backup user, create a file
`personal.mk` formatted as such:
```
CFLAGS+=-DMAKE_HIDDEN_PATHS='"/home/user/Downloads", "/home/vm", "/etc/wireguard/"'
```
