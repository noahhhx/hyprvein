# Two or three disposable NixOS + Hyprland VMs, `a`, `b` (right of a) and optionally `c` (left of a), driven by ./lab.
# Uses the nixpkgs pinned in devenv.lock, so host and guest share one toolchain.
let
  inherit (builtins) fetchTree fromJSON readFile;
  pin = (fromJSON (readFile ../devenv.lock)).nodes.nixpkgs-src.locked;
  nixpkgs = fetchTree { inherit (pin) type owner repo rev narHash; };
  pkgs = import nixpkgs { system = "x86_64-linux"; };

  node =
    name: ip: mac:
    (import "${nixpkgs}/nixos/lib/eval-config.nix" {
      system = null;
      modules = [
        "${nixpkgs}/nixos/modules/virtualisation/qemu-vm.nix"
        ./guest.nix
        {
          nixpkgs.pkgs = pkgs;
          networking.hostName = name;
          systemd.network.networks."10-lan" = {
            matchConfig.MACAddress = mac;
            address = [ "${ip}/24" ];
          };
        }
      ];
    }).config.system.build.vm;
in
{
  a = node "a" "192.168.77.1" "52:54:00:77:00:01";
  b = node "b" "192.168.77.2" "52:54:00:77:00:02";
  c = node "c" "192.168.77.3" "52:54:00:77:00:03";
  # Established equivalent of hyprvein, used to prove the rig itself.
  inherit (pkgs) lan-mouse;
}
