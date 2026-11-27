**English** · [Français](SECURITY.fr.md)

# Security

## Reporting a vulnerability

Please **do not open a public issue** for a security problem. Use GitHub's private reporting
instead: in the repository, open the **Security** tab, then **Report a vulnerability**.

Say what the problem is, how to reproduce it, and what it allows. You will get an answer as soon
as possible; the fix is published before the details are made public, and you are credited if you
wish.

## Supported versions

Hurbex has no stable release yet. Security fixes go into the latest version only.

## What counts as a security problem

For example:

- a secret key, token or personal data exposed by the app or the repository;
- an online table readable or writable by the wrong player (Row Level Security);
- a way to make Hurbex run a program or a command it should not run (for example through a
  `hurbex://` link, a game's properties or a downloaded file);
- a way to overwrite or delete a game save without the safety copy.

Hurbex's own promises (no injection into games, no store password, no secret key in the app) are
described in [docs/privacy.md](docs/privacy.md).
