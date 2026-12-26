# SweetIR (Flipper Zero)

![SweetIR](screenshot.png)

A cute remote to control televisions with your Flipper Zero. Simple interface, intuitive controls, and no extra bloat.

## Development

Pull requests and bug reports are highly encouraged! Feel free to open an issue or submit a PR if you run into any problems or want to contribute improvements.

### Docker Build

```
docker compose run --rm --build sweetir
```

### Native Build

```
ufbt update -b 1.4.3 # optional: set SDK version
ufbt                 # build
ufbt launch          # start
```

## License

This project is distributed under the GNU General Public License v3.0. See [LICENSE](LICENSE) for the full license text.

