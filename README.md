# Snowflakes - just yet another cli program for fun
## Example of work
```console
 *    *    *  *
 **      ** *
 *           * *
 * *  *    *   *
               *
   *          *
```
*yeah, that's it*

## Build & Install (you can use gcc instead)
```console
git clone https://github.com/iamadvisory/snowflakes
cd snowflakes
sudo make COMPILER=clang install
```
*you can also install into user dir*
```console
make COMPILER=clang PREFIX="$HOME/.local" install
```
## Usage
*'q' to exit*
```console
snowflakes
```
