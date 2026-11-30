# base64
A simple base64 encoder / decoder written in C.

### Introduction

I wrote this because I didn't want to have a dependency on openssl or other
packages just to get base64 encoding & decoding. This is one of those cases
where the C language really shows its age: any modern language just gives
you this stuff for free.

For years (decades?) I've just used openssl. I have some code fragments
laying around that I just keep re-using. But that means having to link in
libssl. Which means that openssl must be installed. I got sick of having
that dependency. Plus, this was just an opportunity to do some (very)
old-fashioned C coding.

This code isn't all that great. I don't think it's _terrible_ or anything,
but I didn't write it to be super high performance or anything. I just
wanted it to work. Mostly I use it to take data raw data and put it into
a ".h" file. I've tested it pretty extensively (comparing the results
with the "base64" command). I've run a few thousand files through it
(both binary and text) and it seems to function correctly.

If anybody ever uses this and finds a bug, I'd love to hear about it.
