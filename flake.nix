{
  description = "Whistleblower — Logos Basecamp LP-0017 app";
  inputs = {
    logos-module-builder.url = "github:logos-co/logos-module-builder";
    nix-bundle-lgx.follows = "logos-module-builder/nix-bundle-lgx";
    delivery_module.url = "github:logos-co/logos-delivery-module/1.1.0";
    delivery_module.inputs.logos-module-builder.follows = "logos-module-builder";
    storage_module.url = "github:logos-co/logos-storage-module/b1d82a3";
    storage_module.inputs.logos-module-builder.follows = "logos-module-builder";
  };
  outputs = inputs@{ logos-module-builder, ... }:
    logos-module-builder.lib.mkLogosModule { src = ./.; configFile = ./metadata.json; flakeInputs = inputs; };
}
