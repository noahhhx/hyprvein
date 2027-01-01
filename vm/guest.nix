{ pkgs, ... }:
let
  hyprlandConfig = pkgs.writeText "hyprland.lua" ''
    hl.monitor({ output = "", mode = "preferred", position = "0x0", scale = 1 })
    hl.config({
        -- Flat and unscaled: one mouse count is one pixel.
        input = { sensitivity = 0, accel_profile = "flat", numlock_by_default = true },
        -- Draw the cursor into the frame so screenshots contain it.
        cursor = { no_hardware_cursors = 1, inactive_timeout = 0 },
        animations = { enabled = false },
        misc = { disable_hyprland_logo = true, disable_splash_rendering = true },
        ecosystem = { no_update_news = true, no_donation_nag = true },
    })
    -- Harmless, and leaves a line to count: shows which computer's shortcut ran.
    hl.bind("SUPER + T", hl.dsp.exec_cmd("echo bind >> /tmp/bind"))
  '';

  # Run a command inside the Hyprland session from an SSH login.
  inSession = pkgs.writeShellScriptBin "in-session" ''
    instance=$(hyprctl instances -j | ${pkgs.jq}/bin/jq -er '.[0] | "\(.instance) \(.wl_socket)"') || {
      echo "in-session: Hyprland is not running" >&2
      exit 1
    }
    export HYPRLAND_INSTANCE_SIGNATURE=''${instance% *} WAYLAND_DISPLAY=''${instance#* }
    exec "$@"
  '';
in
{
  virtualisation = {
    memorySize = 2048;
    cores = 4;
    diskImage = null; # tmpfs root: every boot starts clean
    writableStore = false; # host store, read-only: host-built binaries run as is
    restrictNetwork = true; # the SSH NIC can't reach the host or the internet
  };

  boot.kernelParams = [ "console=ttyS0" ];

  programs.hyprland.enable = true;
  services.greetd = {
    enable = true;
    settings.default_session = {
      user = "lab";
      command = "start-hyprland -- --config ${hyprlandConfig}";
    };
  };

  users.users.lab = {
    isNormalUser = true;
    uid = 1000;
    extraGroups = [
      "wheel"
      "input"
      "systemd-journal"
    ];
  };
  security.sudo.wheelNeedsPassword = false;

  # `lab up` passes a throwaway public key in as a systemd credential.
  services.openssh = {
    enable = true;
    settings.PasswordAuthentication = false;
  };

  networking = {
    useNetworkd = true;
    useDHCP = false;
    firewall.enable = false;
    hosts = {
      "192.168.77.1" = [ "a" ];
      "192.168.77.2" = [ "b" ];
      "192.168.77.3" = [ "c" ];
    };
  };
  systemd.network.networks."20-ssh" = {
    matchConfig.MACAddress = "52:54:00:12:34:56"; # QEMU's default NIC
    networkConfig.DHCP = "ipv4";
  };
  systemd.network.wait-online.enable = false;

  environment.systemPackages = [
    inSession
    pkgs.foot
    pkgs.jq
    pkgs.tcpdump
    pkgs.wev
  ];

  documentation.enable = false;
  system.stateVersion = "26.11";
}
