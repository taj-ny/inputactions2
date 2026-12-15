declare module "inputactions" {
    interface InputActionsScript {
        inputActionsInit?(event: InputActionsScriptInitEvent): Promise<void> | void;
        /**
         * Executed after input has been initialized.
         */
        inputActionsPostInit?(event: InputActionsScriptPostInitEvent): Promise<void> | void;
    }

    interface InputActionsScriptInitEvent {
        readonly input: Input;
    }

    interface InputActionsScriptPostInitEvent {
    }
}